// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "model.hpp"
#include "host.hpp"
#include "language.hpp"

namespace calendar {
struct Vocabulary {
    const char* months[12];
    const char* weekdays[7];
    const char* stems[10];
    const char* branches[12];
    const char* leap;
};
inline constexpr Vocabulary english{
    {"First Month", "Second Month", "Third Month", "Fourth Month", "Fifth Month",
     "Sixth Month", "Seventh Month", "Eighth Month", "Ninth Month", "Tenth Month",
     "Eleventh Month", "Twelfth Month"},
    {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday",
     "Saturday", "Sunday"},
    {"jia", "yi", "bing", "ding", "wu",
     "ji", "geng", "xin", "ren", "gui"},
    {"zi", "chou", "yin", "mao", "chen",
     "si", "wu", "wei", "shen", "you",
     "xu", "hai"},
    "Leap "
};
inline constexpr Vocabulary chinese{
    {"正月", "二月", "三月", "四月", "五月",
     "六月", "七月", "八月", "九月", "十月",
     "冬月", "腊月"},
    {"星期一", "星期二", "星期三", "星期四", "星期五",
     "星期六", "星期日"},
    {"甲", "乙", "丙", "丁", "戊",
     "己", "庚", "辛", "壬", "癸"},
    {"子", "丑", "寅", "卯", "辰",
     "巳", "午", "未", "申", "酉",
     "戌", "亥"},
    "闰"
};
inline constexpr Vocabulary korean{
    {"정월", "이월", "삼월", "사월", "오월",
     "유월", "칠월", "팔월", "구월", "시월",
     "동짓달", "섣달"},
    {"월요일", "화요일", "수요일", "목요일", "금요일",
     "토요일", "일요일"},
    {"갑", "을", "병", "정", "무",
     "기", "경", "신", "임", "계"},
    {"자", "축", "인", "묘", "진",
     "사", "오", "미", "신", "유",
     "술", "해"},
    "윤"
};

inline void render(Text& t,Day j,const Date& d,Part part) {
    if (part==dayPart) { t.number(d.day); return; }
    const int locale=language([](unsigned tag) {
        if (tag==code('z','h')) return 1;
        if (tag==code('k','o')) return 2;
        return tag==code('e','n') ? 0 : -1;
    });
    const auto& names=locale==1 ? chinese : locale==2 ? korean : english;
    auto year=[&] {
        t.write(names.stems[(d.year-1)%10]);
        if (!locale) t.put('-');
        t.write(names.branches[(d.year-1)%12]);
    };
    auto month=[&] {
        if (d.special) t.write(names.leap);
        t.write(names.months[d.month-1]);
    };
    if (part==monthPart) { month(); return; }
    if (part==yearPart) { year(); return; }
    const int w=wrap(j,7);
    if (locale) {
        year(); t.write(locale==1 ? "年" : "년 "); month();
        if (locale==2) t.put(' ');
        t.number(d.day); t.write(locale==1 ? "日" : "일");
        if (part==fullPart) { t.put(' '); t.write(names.weekdays[w]); }
    } else {
        if (part==fullPart) { t.write(label(DAY_1+(w+1)%7,names.weekdays[w])); t.write(", "); }
        t.number(d.day); t.put(' '); month(); t.put(' '); year();
    }
}
} // namespace calendar
