// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "module.hpp"
#include <algorithm>
#include <fstream>
#include <vector>

// This table is an independent test input. The provider never sees it.
namespace published {
struct Month {
    int start, year, number;
    bool leap;
    int length;
};
struct Almanac {
    int first{},last{};
    std::vector<Month> months;
    Almanac() {
        std::ifstream file("tests/published-months.json");
        auto expect=[&](const char* token) {
            for (;*token;++token) {
                char c{};
                CHECK((file>>c) && c==*token);
            }
        };
        expect("{\"first_jdn\":"); file>>first;
        expect(",\"last_jdn\":"); file>>last;
        expect(",\"months\":[");
        do {
            if (!months.empty()) expect(",");
            expect("[");
            Month m{};
            file>>m.start; expect(",");
            file>>m.year; expect(",");
            file>>m.number; expect(",");
            file>>std::boolalpha>>m.leap; expect(",");
            file>>m.length; expect("]");
            CHECK(m.number>=1 && m.number<=12 && (m.length==29 || m.length==30));
            if (!months.empty())
                CHECK(months.back().start+months.back().length==m.start);
            months.push_back(m);
        } while ((file>>std::ws).peek()==',');
        expect("]");
        CHECK(first==2415051 && last==2470129 && months.size()==1866);
    }
    bool covers(int j) const { return j>=first && j<=last; }
    const Month* find(int y,int number,bool leap) const {
        auto i=std::lower_bound(months.begin(),months.end(),y,
            [](const Month& m,int target){return m.year<target;});
        for (;i!=months.end() && i->year==y;++i)
            if (i->number==number && i->leap==leap) return &*i;
        return nullptr;
    }
};
inline void check(const API* p) {
    const Almanac a;
    int checked=0, moved=0;
    int64_t actual=0;
    for (int index=0; index<static_cast<int>(a.months.size()); ++index) {
        const auto& m=a.months[index];
        for (int day=1;day<=m.length;++day) {
            const int j=m.start+day-1;
            if (!a.covers(j)) continue;
            Fields f{};
            CHECK(p->fields_from_jdn(p,j,&f));
            CHECK(f.year==(m.year-4)%60+1 && f.auxiliary==(m.year+2636)/60+1);
            CHECK(f.month==m.number && f.day==day && f.special==m.leap);
            CHECK(p->period_start(p,j,&actual) && actual==m.start);
            ++checked;
            if (day!=1 && day!=m.length && j!=a.first && j!=a.last) continue;
            char label[8];
            size_t length=0;
            CHECK(p->format(p,j,Part(1),label,sizeof label,&length));
            CHECK(length==std::strlen(label) && std::to_string(day)==label);
            auto verify=[&](const Month* target,int n,auto move) {
                if (!target) return;
                const auto expected=target->start+std::min(day,target->length)-1;
                if (!a.covers(expected)) return;
                CHECK(move(p,j,n,&actual) && actual==expected);
                ++moved;
            };
            for (int n:{-25,-13,-1,0,1,13,25}) {
                const int target=index+n;
                if (target>=0 && target<static_cast<int>(a.months.size()))
                    verify(&a.months[target],n,p->add_periods);
            }
            for (int n:{-1,0,1}) {
                const Month* target=a.find(m.year+n,m.number,m.leap);
                if (!target && m.leap)
                    target=a.find(m.year+n+(m.number==12),m.number%12+1,false);
                verify(target,n,p->add_years);
            }
        }
    }
    CHECK(checked==a.last-a.first+1 && moved>0);
    std::cout<<checked<<" published dates, "<<moved<<" navigation checks\n";

    // Exercise the joins to the extended projection on both sides of
    // the modern series, from 1880-01-01 through 2119-12-31.
    int64_t j=0;
    CHECK(p->period_start(p,2407716,&j) && j>=2407716-29 && j<=2407716);
    while (j<2495374) {
        int64_t next=0;
        CHECK(p->add_periods(p,j,1,&next));
        CHECK(next-j==29 || next-j==30);
        Fields f{};
        CHECK(p->fields_from_jdn(p,j,&f) && f.day==1);
        CHECK(p->fields_from_jdn(p,next-1,&f) && f.day==next-j);
        CHECK(p->period_start(p,next-1,&actual) && actual==j);
        CHECK(p->add_periods(p,next,-1,&actual) && actual==j);
        CHECK(p->add_periods(p,next-1,0,&actual) && actual==next-1);
        CHECK(p->add_years(p,next-1,0,&actual) && actual==next-1);
        j=next;
    }
}
} // namespace published
