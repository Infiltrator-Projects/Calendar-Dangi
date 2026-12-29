// SPDX-License-Identifier: GPL-3.0-or-later
// Check every saved conversion and navigation case in one pass, so all
// disagreements are visible together before any installer is published.
#include <infiltratr/temporal_calendar.h>
#include <dlfcn.h>
#include <iostream>
#include <string>
#include <cstdint>
int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!library) { std::cerr << dlerror() << '\n'; return 2; }
    using Entry = const InfiltratrTemporalCalendarProvider *(*)();
    auto load = reinterpret_cast<Entry>(dlsym(library, "infiltratr_temporal_calendar_provider_v1"));
    if (!load) return 2;
    auto cal = load();
    int tested = 0, failed = 0;
    auto next = []() {
        std::string value;
        if (!std::getline(std::cin, value, '\0')) throw std::runtime_error("incomplete date case");
        return value;
    };
    std::string op;
    while (std::getline(std::cin, op, '\0')) {
        auto jd = std::stoll(next());
        bool ok;
        if (op == "fields") {
            InfiltratrTemporalCalendarFields actual{12345,12,23,4,true};
            bool success = next() == "true";
            auto y = std::stoll(next());
            int m = std::stoi(next()), d = std::stoi(next()), era = std::stoi(next());
            bool leap = next() == "true";
            ok = cal->fields_from_jdn(cal, jd, &actual) == success &&
                actual.year == y && actual.month == m && actual.day == d &&
                actual.auxiliary == era && actual.special == leap;
            if (!ok) std::cerr << jd << " expected " << y << '/' << m << '/' << d << ' ' << era
                << ' ' << leap << " got " << actual.year << '/' << actual.month << '/' << actual.day
                << ' ' << actual.auxiliary << ' ' << actual.special << '\n';
        } else if (op == "years" || op == "periods" || op == "start") {
            int delta = op == "start" ? 0 : std::stoi(next());
            bool success = next() == "true";
            auto want = std::stoll(next());
            int64_t result = 1234567890;
            bool got = op == "start" ? cal->period_start(cal, jd, &result) :
                (op == "years" ? cal->add_years : cal->add_periods)(cal,jd,delta,&result);
            ok = got == success && result == want;
            if (!ok) std::cerr << op << ' ' << jd << ' ' << delta << " expected " << want
                               << " got " << result << '\n';
        } else if (op == "calendar_format") {
            for (int i = 0; i != 5; ++i) next();
            continue; // The regular format suite checks the byte and capacity contract.
        } else return 2;
        ++tested;
        if (!ok) ++failed;
    }
    std::cout << tested << " calculations, " << failed << " differences\n";
    dlclose(library);
    return (tested == 0 || failed != 0);
}
