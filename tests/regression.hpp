// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 19, 10, 1, 76, false},
        {2408762, true, 19, 10, 2, 76, false},
        {2440588, true, 46, 11, 24, 77, false},
        {2451545, true, 16, 11, 25, 78, false},
        {2460311, true, 40, 11, 20, 78, false},
        {2518000, true, 18, 11, 7, 81, false},
        {2518001, true, 18, 11, 8, 81, false},
        {260090, true, 16, 12, 5, -22, false},
        {594571, true, 32, 8, 23, -7, false},
        {1244983, true, 13, 6, 24, 23, false},
        {1721269, true, 57, 6, 11, 44, false},
        {2073154, true, 60, 12, 9, 60, false},
        {2337169, true, 3, 9, 21, 73, false},
        {2415084, true, 37, 2, 5, 76, false},
        {2416293, true, 40, 5, 3, 76, true},
        {2417556, true, 43, 10, 26, 76, false},
        {2418189, true, 45, 8, 9, 76, false},
        {2419449, true, 48, 12, 29, 76, false},
        {2420712, true, 52, 6, 22, 76, false},
        {2421975, true, 55, 12, 15, 76, false},
        {2422608, true, 57, 8, 29, 76, false},
        {2423871, true, 1, 2, 21, 77, false},
        {2425131, true, 4, 8, 12, 77, false},
        {2426391, true, 8, 1, 2, 77, false},
        {2427021, true, 9, 10, 12, 77, false},
        {2428278, true, 13, 3, 28, 77, false},
        {2429541, true, 16, 8, 22, 77, false},
        {2430801, true, 20, 2, 12, 77, false},
        {2431431, true, 21, 10, 21, 77, false},
        {2432694, true, 25, 4, 14, 77, false},
        {2433957, true, 28, 10, 8, 77, false},
        {2435220, true, 32, 3, 1, 77, true},
        {2435853, true, 33, 12, 14, 77, false},
        {2437116, true, 37, 6, 7, 77, false},
        {2438373, true, 40, 10, 24, 77, false},
        {2439636, true, 44, 4, 17, 77, false},
        {2440896, true, 47, 10, 7, 77, false},
        {2441526, true, 49, 6, 17, 77, false},
        {2442789, true, 52, 12, 11, 77, false},
        {2444049, true, 56, 6, 1, 77, false},
        {2445309, true, 59, 10, 20, 77, false},
        {2445939, true, 1, 7, 30, 78, false},
        {2447202, true, 4, 12, 23, 78, false},
        {2448465, true, 8, 6, 16, 78, false},
        {2449725, true, 11, 12, 7, 78, false},
        {2450349, true, 13, 8, 10, 78, false},
        {2451323, true, 16, 4, 10, 78, false},
        {2451744, true, 17, 6, 17, 78, false},
        {2452165, true, 18, 7, 25, 78, false},
        {2452578, true, 19, 9, 25, 78, false},
        {2453838, true, 23, 3, 15, 78, false},
        {2455101, true, 26, 8, 8, 78, false},
        {2456361, true, 30, 1, 28, 78, false},
        {2456994, true, 31, 10, 11, 78, false},
        {2458257, true, 35, 4, 4, 78, false},
        {2459517, true, 38, 9, 24, 78, false},
        {2460780, true, 42, 3, 17, 78, false},
        {2461410, true, 43, 11, 27, 78, false},
        {2462670, true, 47, 5, 17, 78, false},
        {2463933, true, 50, 11, 10, 78, false},
        {2465193, true, 54, 3, 29, 78, false},
        {2466456, true, 57, 9, 23, 78, false},
        {2467083, true, 59, 6, 1, 78, false},
        {2468343, true, 2, 11, 21, 79, false},
        {2469603, true, 6, 5, 11, 79, false},
        {2470863, true, 9, 10, 1, 79, false},
        {2471496, true, 11, 7, 13, 79, false},
        {2472759, true, 15, 1, 7, 79, false},
        {2474007, true, 18, 5, 14, 79, false},
        {2475267, true, 21, 11, 5, 79, false},
        {2475900, true, 23, 7, 17, 79, false},
        {2477160, true, 27, 1, 7, 79, false},
        {2478423, true, 30, 6, 30, 79, false},
        {2479686, true, 33, 12, 23, 79, false},
        {2480313, true, 35, 9, 1, 79, false},
        {2481576, true, 39, 2, 24, 79, false},
        {2482839, true, 42, 7, 17, 79, false},
        {2484102, true, 46, 1, 9, 79, false},
        {2484732, true, 47, 9, 20, 79, false},
        {2485992, true, 51, 3, 10, 79, false},
        {2487255, true, 54, 9, 4, 79, false},
        {2494723, true, 15, 2, 30, 80, false},
        {2742006, true, 32, 2, 23, 91, false},
        {3236475, true, 6, 1, 2, 114, false},
        {3949153, true, 37, 3, 19, 146, false},
        {4678466, true, 54, 1, 15, 179, false},
        {5373481, true, 36, 11, 28, 211, false},
        {2457811, true, 34, 2, 1, 78, false},
        {0, true, 24, 10, 21, -34, false},
        {2415080, true, 37, 2, 1, 76, false},
        {2451604, true, 17, 1, 25, 78, false},
        {2460676, true, 41, 12, 1, 78, false},
        {2460026, true, 40, 2, 1, 78, true},
        {2463954, true, 50, 11, 1, 78, true},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408761},
        {2408761, 1, -25, true, 2408023},
        {2408761, 1, -1, true, 2408731},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408790},
        {2408761, 1, 25, true, 2409499},
        {2408761, 2, -25, true, 2399635},
        {2408761, 2, -1, true, 2408407},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409115},
        {2408761, 2, 25, true, 2417886},
        {2408762, 0, 0, true, 2408761},
        {2408762, 1, -25, true, 2408024},
        {2408762, 1, -1, true, 2408732},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408791},
        {2408762, 1, 25, true, 2409500},
        {2408762, 2, -25, true, 2399636},
        {2408762, 2, -1, true, 2408408},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409116},
        {2408762, 2, 25, true, 2417887},
        {2440588, 0, 0, true, 2440565},
        {2440588, 1, -25, true, 2439850},
        {2440588, 1, -1, true, 2440559},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440618},
        {2440588, 1, 25, true, 2441327},
        {2440588, 2, -25, true, 2431463},
        {2440588, 2, -1, true, 2440234},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440943},
        {2440588, 2, 25, true, 2449713},
        {2451545, 0, 0, true, 2451521},
        {2451545, 1, -25, true, 2450807},
        {2451545, 1, -1, true, 2451515},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451575},
        {2451545, 1, 25, true, 2452283},
        {2451545, 2, -25, true, 2442420},
        {2451545, 2, -1, true, 2451191},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451899},
        {2451545, 2, 25, true, 2460670},
        {2460311, 0, 0, true, 2460292},
        {2460311, 1, -25, true, 2459572},
        {2460311, 1, -1, true, 2460281},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460340},
        {2460311, 1, 25, true, 2461049},
        {2460311, 2, -25, true, 2451186},
        {2460311, 2, -1, true, 2459927},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460665},
        {2460311, 2, 25, true, 2469436},
        {2518000, 0, 0, true, 2517994},
        {2518000, 1, -25, true, 2517262},
        {2518000, 1, -1, true, 2517971},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518030},
        {2518000, 1, 25, true, 2518739},
        {2518000, 2, -25, true, 2508876},
        {2518000, 2, -1, true, 2517646},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518355},
        {2518000, 2, 25, true, 2527125},
        {2518001, 0, 0, true, 2517994},
        {2518001, 1, -25, true, 2517263},
        {2518001, 1, -1, true, 2517972},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518031},
        {2518001, 1, 25, true, 2518740},
        {2518001, 2, -25, true, 2508877},
        {2518001, 2, -1, true, 2517647},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518356},
        {2518001, 2, 25, true, 2527126},
        {2460311, 1, -1, true, 2460281},
        {2460345, 0, 0, true, 2460321},
        {2460379, 2, 1, true, 2460733},
        {2460430, 1, 1, true, 2460459},
        {2460464, 2, 1, true, 2460819},
        {2460515, 1, 1, true, 2460544},
        {2460549, 2, -1, true, 2460195},
        {2460600, 1, -1, true, 2460570},
        {2460634, 2, -1, true, 2460280},
        {2460685, 1, -1, true, 2460655},
        {2460719, 0, 0, true, 2460705},
        {2460753, 2, 1, true, 2461137},
        {2460804, 0, 0, true, 2460794},
        {2460838, 2, 1, true, 2461222},
        {2460889, 1, 1, true, 2460918},
        {2460923, 2, -1, true, 2460539},
        {2460974, 1, 1, true, 2461004},
        {2461008, 2, -1, true, 2460624},
        {2461059, 1, -1, true, 2461029},
        {2461093, 0, 0, true, 2461089},
        {2461144, 1, -1, true, 2461114},
        {2461178, 0, 0, true, 2461178},
        {2461212, 2, 1, true, 2461567},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461652},
        {2461348, 1, 1, true, 2461377},
        {2461382, 2, -1, true, 2461028},
        {2461433, 1, -1, true, 2461403},
        {2461467, 2, -1, true, 2461112},
        {2461518, 1, -1, true, 2461488},
        {2461552, 0, 0, true, 2461532},
        {2461586, 2, 1, true, 2461940},
        {2461637, 0, 0, true, 2461620},
        {2461671, 2, 1, true, 2462055},
        {2461722, 1, 1, true, 2461752},
        {2461756, 2, 1, true, 2462140},
        {2798212, 1, 0, true, 2798212},
        {2798212, 2, 0, true, 2798212},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en", 2460311, 5, "Monday, 20 Eleventh Month gui-mao"},
        {"en_AU", 2461324, 3, "bing-wu"},
        {"zh_TW", 2461324, 3, "丙午"},
        {"ko_KR", 2461324, 3, "병오"},
        {"en_AU", 0, 5, "Monday, 21 Tenth Month ding-hai"},
        {"en_AU", 2415080, 5, "Thursday, 1 Second Month geng-zi"},
        {"en_AU", 2451604, 5, "Tuesday, 25 First Month geng-chen"},
        {"en_AU", 2460676, 5, "Tuesday, 1 Twelfth Month jia-chen"},
        {"en_AU", 2460026, 5, "Wednesday, 1 Leap Second Month gui-mao"},
        {"en_AU", 2463954, 5, "Thursday, 1 Leap Eleventh Month gui-chou"},
        {"zh", 2460375, 5, "甲辰年正月25日 星期二"},
        {"ko", 2460375, 5, "갑진년 정월 25일 화요일"},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 207 fixed cases and calendar boundary checks");
}
