// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "core.hpp"
#include "angles.hpp"
#include "orbit.hpp"
#include "phases.hpp"

namespace calendar {
inline constexpr Day low = -97559412, high = 102440587;
constexpr bool valid(Day j) { return j>=low && j<=high; }
// Civil offsets of the Korean projection, expressed as fractions of a day.
constexpr double zone(Day j) {
    if (j>=2434823 && j<2437522) return 8.5/24;
    if (j>=2419403) return 9.0/24;
    if (j>=2413926 && j<2414291) return 7.0/24;
    return 8.0/24;
}
inline Day localDay(double utc) {
    return sky::floorDay(utc+zone(sky::floorDay(utc)));
}
inline Day moon(Day k) {
    return sky::memo<512>(k,[=] {
        if (k>=-1249 && k<=1262) return localDay(sky::newMoon(k));
        // A conjunction belongs to the civil day containing it.
        return sky::midnightAfter(k,zone)-1;
    });
}
inline Day serial(Day j) {
    const Day k=sky::estimate(j);
    const Day a=moon(k);
    if (j<a) return k-1;
    return k+(j-a>=29 && j>=moon(k+1));
}
inline double midnight(Day j) {
    const double instant=j-zone(j);
    if (j>=2414600 && j<2488900) return sky::solarLongitude(instant);
    return sky::solar(instant).longitude;
}
inline Day solsticeMonth(Day y) {
    return sky::memo<128>(y,[=] {
        Day a=sky::floorDay(2451900.5+(y-2000)*sky::tropical)-8;
        for (int step=8;step;step/=2) {
            if (sky::signedAngle(midnight(a+step)-270)<0) a+=step;
        }
        return serial(a);
    });
}
inline int sector(Day k) {
    return wrap(sky::floorDay(midnight(moon(k))/30),12);
}

// Month eleven contains the December solstice. A thirteen-month span
// doubles the first month number whose successor has no principal term.
// Compare midnight sectors so a term on the conjunction date belongs to
// that new month, irrespective of which instant occurred first.
struct Span {
    Day year, first;
    int count, repeated;
    explicit Span(Day y):year(y),first(solsticeMonth(y)),
        count(static_cast<int>(solsticeMonth(y+1)-first)),repeated(0) {
        if (count==13) repeated=static_cast<int>(sky::memo<128>(year,[this] {
            int previous=sector(first+1);
            for (int i=1;i<=12;++i) {
                int next=sector(first+i+1);
                if (previous==next) return i;
                previous=next;
            }
            return 0;
        }));
    }
    bool contains(Day k) const {
        return (count==12 || count==13) && k>=first && k<first+count;
    }
};
struct Month {
    Day start,year;
    int number,length;
    bool extra;
};
inline bool decode(Day k,const Span& span,Month& result) {
    if (!span.contains(k)) return false;
    const int index=static_cast<int>(k-span.first);
    const bool skipped=span.repeated && index>=span.repeated;
    const int ordinal=index-skipped;
    const Day a=moon(k), length=moon(k+1)-a;
    if (length!=29 && length!=30) return false;
    result={a,span.year+(ordinal>=2),1+(10+ordinal)%12,static_cast<int>(length),
            skipped && index==span.repeated};
    return true;
}
inline bool monthAt(Day k,Month& result) {
    if (k<sky::estimate(low)-1 || k>sky::estimate(high)+1) return false;
    Day y=2000+sky::floorDay((moon(k)-2451900.5)/sky::tropical);
    if (k<solsticeMonth(y)) --y;
    else if (k>=solsticeMonth(y+1)) ++y;
    return decode(k,Span(y),result);
}
// Invert the numbering directly. Months 11 and 12 have the same civil
// year as their solstice, months 1 through 10 belong to the following year.
inline bool byName(Day y,int number,bool extra,Month& result) {
    if (y< -300000 || y>300000) return false;
    const Span span(y-(number<=10));
    const int ordinal=(number+1)%12;
    int i=ordinal+(span.repeated && ordinal>=span.repeated);
    if (extra) {
        if (span.repeated!=ordinal+1) return false;
        ++i;
    }
    return decode(span.first+i,span,result) && result.year==y &&
           result.number==number && result.extra==extra;
}
inline bool readDate(Day j,Date& d) {
    Month m{};
    if (!monthAt(serial(j),m) || j<m.start || j>=m.start+m.length) return false;
    const Day n=m.year+2636;
    d={1+wrap(n,60),m.number,1+static_cast<int>(j-m.start),
       static_cast<int>(quotient(n,60)+1),m.extra};
    return true;
}
inline bool move(Day j,Day amount,bool years,Day& out) {
    const Day k=serial(j);
    Month at{},target{};
    if (!monthAt(k,at)) return false;
    if (!years) {
        if (!monthAt(k+amount,target)) return false;
    } else {
        Day y=at.year+amount;
        if (!byName(y,at.number,at.extra,target)) {
            // If the intercalary month is absent, advance to the next regular one.
            if (!at.extra) return false;
            if (!byName(y+(at.number==12),at.number%12+1,false,target)) return false;
        }
    }
    out=target.start+lesser(static_cast<int>(j-at.start),target.length-1);
    return true;
}

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
