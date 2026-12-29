// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
/* Use the published year table first and calculate other dates in the provider. */
#include <infiltratr/temporal_calendar.h>
#ifndef _WIN32
#include <langinfo.h>
#endif
#include <glib.h>
#include <stdint.h>
#include <string.h>
#include "calendar-types.h"
#include "calendar-engine-types.h"
#include "catalogue.h"
#include "julian-day.h"
#include "lunar-data.h"

typedef struct LunarMonth {
    int64_t start, year;
    int month, length;
    gboolean leap;
} LunarMonth;

static int64_t floor_divide(int64_t value, int64_t divisor)
{
    return value / divisor - (value % divisor < 0 ? 1 : 0);
}

static int64_t related_year(const CalendarCalendarFields *f)
{
    return ((int64_t)f->auxiliary - 1) * 60 + f->year - 1 - 2636;
}

static gboolean month_at(int64_t index, LunarMonth *out)
{
    if (out == NULL || index < 0 || index >= LUNAR_MONTH_COUNT) return FALSE;
    size_t low = 0, high = G_N_ELEMENTS(lunar_years);
    while (low + 1 < high) {
        const size_t mid = low + (high - low) / 2;
        if (lunar_prefix[mid] <= index) low = mid; else high = mid;
    }
    const LunarYear *year = &lunar_years[low];
    const unsigned ordinal = (unsigned)(index - lunar_prefix[low]);
    int64_t start = year->start;
    for (unsigned i = 0; i < ordinal; ++i) start += 29 + ((year->lengths >> i) & 1U);
    const unsigned number = ordinal + 1U;
    *out = (LunarMonth){ start, LUNAR_FIRST_YEAR + (int64_t)low,
        (int)(number - (year->leap != 0U && number >= year->leap ? 1U : 0U)),
        29 + (int)((year->lengths >> ordinal) & 1U),
        year->leap != 0U && number == year->leap };
    return TRUE;
}

static gboolean month_key(int64_t year, int month, gboolean leap,
                          int64_t *index, LunarMonth *out)
{
    if (year < LUNAR_FIRST_YEAR || year > LUNAR_LAST_YEAR) return FALSE;
    const size_t y = (size_t)(year - LUNAR_FIRST_YEAR);
    for (int64_t i = lunar_prefix[y]; i < lunar_prefix[y + 1U]; ++i) {
        LunarMonth candidate;
        if (!month_at(i, &candidate)) return FALSE;
        if (candidate.month == month && candidate.leap == leap) {
            if (index != NULL) *index = i;
            if (out != NULL) *out = candidate;
            return TRUE;
        }
    }
    return FALSE;
}

static gboolean date_at(int64_t jdn, CalendarCalendarFields *out,
                         int64_t *index)
{
    if (jdn < lunar_years[0].start || jdn >= LUNAR_END_JDN) return FALSE;
    int64_t low = 0, high = LUNAR_MONTH_COUNT;
    while (low + 1 < high) {
        const int64_t mid = low + (high - low) / 2;
        LunarMonth candidate;
        if (!month_at(mid, &candidate)) return FALSE;
        if (candidate.start <= jdn) low = mid; else high = mid;
    }
    LunarMonth month;
    if (!month_at(low, &month)) return FALSE;
    if (out != NULL) *out = (CalendarCalendarFields){
        (month.year - 4) % 60 + 1, month.month,
        (int)(jdn - month.start + 1), (int)((month.year + 2636) / 60 + 1), month.leap };
    if (index != NULL) *index = low;
    return TRUE;
}

// The argument is a continuous day count, with midnight at the
// integer civil JDN. Angles are in degrees except at trig boundaries.
#include <math.h>
static const double radians_per_degree = 0.01745329251994329577;
static const double civil_year = 365.242191;
static const double mean_lunation = 360.0 / (13.1763966 - 360.0 / 365.242191);
static const double reference_moon = 2451550.76;

static double sine_deg(double angle)
{
    return sin(remainder(angle, 360.0) * radians_per_degree);
}

static double sun_longitude(double day, double *anomaly)
{
    const double eccentricity = 0.016713;
    const double mean = remainder((day - 2447892.0) * (360.0 / civil_year)
                                  + 279.403303 - 282.768422, 360.0);
    const double m = mean * radians_per_degree;
    if (anomaly) *anomaly = mean;
    // Solve Kepler's equation for the eccentric anomaly.
    double e = m;
    for (int iter = 0; iter != 5; ++iter)
        e -= (e - eccentricity * sin(e) - m) / (1.0 - eccentricity * cos(e));
    const double y = sqrt(1.0 - eccentricity * eccentricity) * sin(e);
    return 282.768422 + atan2(y, cos(e) - eccentricity) / radians_per_degree;
}

static double elongation(double day)
{
    const double d = day - 2447892.0;
    double solar_anomaly;
    const double sun = sun_longitude(day, &solar_anomaly);
    const double mean = remainder(318.351648 + 13.1763966 * d, 360.0);
    const double perigee = remainder(36.340410 + 0.1114041 * d, 360.0);
    const double twice = 2.0 * (mean - sun);
    const double annual = sine_deg(solar_anomaly);
    const double evection = 1.2739 * sine_deg(twice - (mean - perigee));
    const double anomaly = mean - perigee + evection - (0.1858 + 0.37) * annual;
    const double centre = 6.2886 * sine_deg(anomaly) + 0.214 * sine_deg(2.0 * anomaly);
    const double orbit = mean + evection + centre - 0.1858 * annual;
    const double longitude = orbit + 0.6583 * sine_deg(2.0 * (orbit - sun));
    const double node = remainder(318.510107 - 0.0529539 * d - 0.16 * annual, 360.0);
    const double arg = (longitude - node) * radians_per_degree;
    const double projected = atan2(sin(arg) * cos(5.145366 * radians_per_degree),
                                   cos(arg)) / radians_per_degree;
    return remainder(projected + node - sun, 360.0);
}

static int64_t lunation_near(int64_t jdn)
{
    return (int64_t)floor(((double)jdn - reference_moon) / mean_lunation);
}

static bool in_domain(int64_t jdn)
{
    return jdn >= INT64_C(-97559412) && jdn <= INT64_C(102440587);
}

// An index of zero denotes the conjunction in January 2000. The first
// month of lunar year 2000 begins with conjunction number one.
static int64_t first_index(void)
{
    return 1 - (int64_t)lunar_prefix[2000 - LUNAR_FIRST_YEAR];
}

static double zone_days(int64_t jdn)
{
    // Local civil offsets defining the Korean lunar projection.
    if (jdn >= 2419403) return 9.0 / 24.0;
    if (jdn >= 2413926 && jdn < 2414291) return 7.0 / 24.0;
    return 8.0 / 24.0;
}

static int64_t lunar_start(int64_t serial)
{
    const int64_t index = serial - first_index();
    LunarMonth item;
    if (month_at(index, &item)) return item.start;
    if (index == LUNAR_MONTH_COUNT) return LUNAR_END_JDN;
    const int64_t guess = (int64_t)floor(reference_moon + (double)serial * mean_lunation);
    int64_t lo = guess - 4, hi = guess + 4;
    while (lo + 1 < hi) {
        const int64_t mid = lo + (hi - lo) / 2;
        if (elongation((double)mid - zone_days(mid)) >= 0.0) hi = mid;
        else lo = mid;
    }
    return lo;
}

static int64_t serial_at(int64_t day)
{
    const int64_t k = lunation_near(day);
    if (lunar_start(k) > day) return k - 1;
    return lunar_start(k + 1) <= day ? k + 1 : k;
}

// Month eleven contains the December solstice. In a thirteen-month
// solstice interval, the first month without a principal term repeats
// the previous number. Compare local midnights, including the whole day
// of each conjunction even when a term precedes the instant of new moon.
static int64_t winter_month(int64_t year)
{
    int64_t lo = (int64_t)floor(2451900.5 + (double)(year - 2000) * civil_year) - 8;
    int64_t hi = lo + 16;
    while (lo + 1 < hi) {
        const int64_t mid = lo + (hi - lo) / 2;
        const double lon = sun_longitude((double)mid - zone_days(mid), NULL);
        if (remainder(lon - 270.0, 360.0) < 0.0) lo = mid;
        else hi = mid;
    }
    return serial_at(lo);
}

static int principal_sector(int64_t start)
{
    const double angle = sun_longitude((double)start - zone_days(start), NULL);
    return (int)floor(angle / 30.0) % 12;
}

static gboolean calendar_month(int64_t k, LunarMonth *out)
{
    if (k < -3400000 || k > 3400000) return FALSE;
    if (month_at(k - first_index(), out)) return TRUE;
    const int64_t day = lunar_start(k);
    const int64_t length = lunar_start(k + 1) - day;
    if (length < 29 || length > 30) return FALSE;
    int64_t winter = 2000 + (int64_t)floor(((double)day - 2451900.5) / civil_year);
    if (k < winter_month(winter)) --winter;
    else if (k >= winter_month(winter + 1)) ++winter;
    const int64_t first = winter_month(winter), end = winter_month(winter + 1);
    if (k < first || k >= end || (end - first != 12 && end - first != 13)) return FALSE;
    int ordinal = (int)(k - first);
    gboolean leap = FALSE;
    if (end - first == 13) {
        for (int64_t i = first + 1; i <= k; ++i) {
            if (principal_sector(lunar_start(i)) == principal_sector(lunar_start(i + 1))) {
                leap = (i == k);
                --ordinal;
                break;
            }
        }
    }
    *out = (LunarMonth){day, winter + (ordinal >= 2), (ordinal + 10) % 12 + 1, (int)length, leap};
    return TRUE;
}

static gboolean find_month(int64_t year, int number, gboolean leap, LunarMonth *out)
{
    if (year >= LUNAR_FIRST_YEAR && year <= LUNAR_LAST_YEAR)
        return month_key(year, number, leap, NULL, out);
    if (year < -300000 || year > 300000) return FALSE;
    const int64_t begin = winter_month(year - 1);
    for (int i = 1; i <= 15; ++i) {
        LunarMonth m;
        if (calendar_month(begin + i, &m) && m.year == year && m.month == number && m.leap == leap) {
            *out = m;
            return TRUE;
        }
    }
    return FALSE;
}

static gboolean chronology_fields(int64_t jdn, CalendarCalendarFields *out)
{
    if (!in_domain(jdn) || !out) return FALSE;
    if (date_at(jdn, out, NULL)) return TRUE;
    LunarMonth m;
    if (!calendar_month(serial_at(jdn), &m) || jdn < m.start || jdn >= m.start + m.length)
        return FALSE;
    const int64_t cycle = floor_divide(m.year + 2636, 60);
    *out = (CalendarCalendarFields){m.year + 2636 - cycle * 60 + 1,
        m.month, (int)(jdn - m.start + 1), (int)(cycle + 1), m.leap};
    return TRUE;
}

static bool fields(const InfiltratrTemporalCalendarProvider *self,
                         int64_t jdn, InfiltratrTemporalCalendarFields *out)
{
    (void)self;
    CalendarCalendarFields f;
    if (out == NULL || !chronology_fields(jdn, &f)) return FALSE;
    *out = (InfiltratrTemporalCalendarFields){ f.year, f.month, f.day, f.auxiliary, f.special != FALSE };
    return TRUE;
}

static bool period_start(const InfiltratrTemporalCalendarProvider *self,
                               int64_t jdn, int64_t *out)
{
    (void)self;
    CalendarCalendarFields f, check;
    if (out == NULL || !chronology_fields(jdn, &f)) return FALSE;
    const int64_t candidate = jdn - f.day + 1;
    if (!chronology_fields(candidate, &check) || check.day != 1 ||
        check.year != f.year || check.month != f.month ||
        check.special != f.special || check.auxiliary != f.auxiliary) return FALSE;
    *out = candidate;
    return TRUE;
}

static bool periods(const InfiltratrTemporalCalendarProvider *self,
                    int64_t jdn, int32_t amount, int64_t *out)
{
    (void)self;
    CalendarCalendarFields current, verify;
    if (!out || !chronology_fields(jdn, &current)) return false;
    int64_t index;
    const int64_t serial = date_at(jdn, NULL, &index) ? first_index() + index : serial_at(jdn);
    LunarMonth target;
    if (!calendar_month(serial + amount, &target)) return false;
    const int64_t value = target.start + MIN(current.day, target.length) - 1;
    if (!chronology_fields(value, &verify)) return false;
    *out = value;
    return true;
}

static bool years(const InfiltratrTemporalCalendarProvider *self,
                  int64_t jdn, int32_t amount, int64_t *out)
{
    (void)self;
    CalendarCalendarFields current, verify;
    if (!out || !chronology_fields(jdn, &current)) return false;
    int64_t year = related_year(&current) + amount;
    int number = current.month;
    LunarMonth target;
    if (!find_month(year, number, current.special, &target)) {
        // A leap month absent in the target year advances to the next ordinary month.
        if (!current.special) return false;
        if (++number > 12) { number = 1; ++year; }
        if (!find_month(year, number, FALSE, &target)) return false;
    }
    const int64_t value = target.start + MIN(current.day, target.length) - 1;
    if (!chronology_fields(value, &verify)) return false;
    *out = value;
    return true;
}

static bool format(const InfiltratrTemporalCalendarProvider *self,
                         int64_t jdn, InfiltratrTemporalCalendarDatePart part,
                         char *buffer, size_t capacity, size_t *length)
{
    // Format the very same fields used for conversion and navigation.
    InfiltratrTemporalCalendarFields date;
    if (!buffer || capacity == 0U || part < INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY ||
        part > INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL ||
        !fields(self, jdn, &date)) return false;
    static const char *const months[] = {"First Month", "Second Month", "Third Month", "Fourth Month", "Fifth Month", "Sixth Month", "Seventh Month", "Eighth Month", "Ninth Month", "Tenth Month", "Eleventh Month", "Twelfth Month"};
    if (date.month < 1 || (size_t)date.month > G_N_ELEMENTS(months)) return false;
    const int w = (int)((jdn % 7 + 7) % 7);
    static const char *const days[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    const char *weekday = days[w];
    const char *month = months[date.month - 1];
#ifndef _WIN32
    const char *day_name = nl_langinfo((nl_item)(DAY_1 + ((w + 1) % 7)));
    if (day_name && *day_name && g_utf8_validate(day_name, -1, NULL)) weekday = day_name;
#endif
    const char *language = g_get_language_names()[0];
    const gboolean local = language && strncmp(language, "ko", 2U) == 0;
    if (local) {
        static const char *const translated[] = {"정월", "이월", "삼월", "사월", "오월", "유월", "칠월", "팔월", "구월", "시월", "동짓달", "섣달"};
        static const char *const names[] = {"월요일", "화요일", "수요일", "목요일", "금요일", "토요일", "일요일"};
        weekday = names[w];
        month = translated[date.month - 1];
    }
    char year[96];
    static const char *const stems[] = {"jia", "yi", "bing", "ding", "wu", "ji", "geng", "xin", "ren", "gui"};
    static const char *const branches[] = {"zi", "chou", "yin", "mao", "chen", "si", "wu", "wei", "shen", "you", "xu", "hai"};
    static const char *const local_stems[] = {"갑", "을", "병", "정", "무", "기", "경", "신", "임", "계"};
    static const char *const local_branches[] = {"자", "축", "인", "묘", "진", "사", "오", "미", "신", "유", "술", "해"};
    if (date.year < 1 || date.year > 60) return false;
    const int cycle = (int)date.year - 1;
    g_snprintf(year, sizeof year, "%s%s%s", (local ? local_stems : stems)[cycle % 10],
               local ? "" : "-", (local ? local_branches : branches)[cycle % 12]);
    char leap_text[128];
    if (date.special) {
        g_snprintf(leap_text, sizeof leap_text, "%s%s", local ? "윤" : "Leap ", month);
        month = leap_text;
    }
    gchar *result = NULL;
    switch (part) {
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY: result = g_strdup_printf("%d", date.day); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_MONTH: result = g_strdup(month); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_YEAR: result = g_strdup(year); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_SHORT:
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL: {
        const gboolean full = part == INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL;
        if (local) {
            result = g_strdup_printf("%s년 %s %d일%s%s", year, month, date.day,
                                     full ? " " : "", full ? weekday : "");
            break;
        }
        result = g_strdup_printf("%s%s%d %s %s%s", full ? weekday : "", full ? ", " : "",
                                 date.day, month, year, "");
        break;
    }
    default: return false;
    }
    const size_t size = strlen(result);
    if (size >= capacity) { g_free(result); return false; }
    memcpy(buffer, result, size + 1U);
    if (length) *length = size;
    g_free(result);
    return true;
}

static const InfiltratrTemporalResourceMetadata metadata = {
    sizeof(InfiltratrTemporalResourceMetadata), INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    INFILTRATR_TEMPORAL_RESOURCE_CALENDAR, RESOURCE_ID, INFILTRATR_TEMPORAL_DISPLAY_NAME,
    false, false, false
};
static const InfiltratrTemporalCalendarProvider provider = {
    sizeof(InfiltratrTemporalCalendarProvider), INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_ABI,
    RESOURCE_ID, fields, format, period_start, periods, years
};
#if defined(_WIN32)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif
EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void);
EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void);
EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void) { return &metadata; }
EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void) { return &provider; }
