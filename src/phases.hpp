// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "orbit.hpp"
namespace calendar::sky {
// Piecewise TT minus UT in seconds. The NASA eclipse canon segments here
// cover the modern conjunction series only, including its two end margins.
inline double deltaT(double y) {
    struct Segment { int end, origin; double c[6]; };
    static constexpr Segment segments[]={
        {1920,1900,{-2.79,1.494119,-0.0598939,0.0061966,-0.000197,0}},
        {1941,1920,{21.20,0.84493,-0.0761,0.0020936,0,0}},
        {1961,1950,{29.07,0.407,-1.0/233,1.0/2547,0,0}},
        {1986,1975,{45.45,1.067,-1.0/260,-1.0/718,0,0}},
        {2005,2000,{63.86,0.3345,-0.060374,0.0017275,0.000651814,0.00002373599}},
        {2050,2000,{62.92,0.32217,0.005589,0,0,0}}
    };
    for (const auto& segment:segments) {
        if (y>=segment.end) continue;
        double result=0;
        for (int i=5;i>=0;--i) result=result*(y-segment.origin)+segment.c[i];
        return result;
    }
    const double u=y-1820;
    return -20+0.0032*u*u-0.5628*(2150-y);
}

// New moon (Meeus, Astronomical Algorithms ch. 49). Express the phase
// correction as integer multiples of 1e-5 days and the planetary terms in
// millionths of a day. k=0 is the January 2000 conjunction.
inline double newMoon(double k) {
    struct Harmonic { int weight, lunar, solar, twiceLatitude, power; };
    static constexpr Harmonic series[]={
        {-40720,1,0,0,0}, {17241,0,1,0,1}, {1608,2,0,0,0}, {1039,0,0,1,0},
        {739,1,-1,0,1}, {-514,1,1,0,1}, {208,0,2,0,2}, {-111,1,0,-1,0},
        {-57,1,0,1,0}, {56,2,1,0,1}, {-42,3,0,0,0}, {42,0,1,1,1},
        {38,0,1,-1,1}, {-24,2,-1,0,1}, {-7,1,2,0,0}, {4,2,0,-1,0},
        {-4,0,3,0,0}, {3,1,1,-1,0}, {3,2,0,1,0}, {-3,1,1,1,0},
        {2,1,-1,1,0}, {-2,1,-1,-1,0}, {-2,3,1,0,0}, {2,4,0,0,0}
    };
    struct Planet { int weight; double angle, rate; };
    static constexpr Planet planets[]={
        {165,251.88,0.016321}, {164,251.83,26.651886}, {126,349.42,36.412478},
        {110,84.66,18.206239}, {62,141.74,53.303771}, {60,207.14,2.453732},
        {56,154.84,7.306860}, {47,34.52,27.261239}, {42,207.19,0.121824},
        {40,291.34,1.844379}, {37,161.72,24.198154}, {35,239.56,25.513099},
        {23,331.55,3.592518}
    };
    const double t=k/1236.85, square=t*t;
    const double e=1-0.002516*t-0.0000074*square;
    const double factor[]={1,e,e*e};
    const double m=201.5643+385.81693528*k+square*(0.0107582+0.00001238*t-0.000000058*square);
    const double s=2.5534+29.10535670*k-square*(0.0000014+0.00000011*t);
    const double f=2*(160.7108+390.67050284*k+square*(-0.0016118-0.00000227*t+0.000000011*square));
    const double node=124.7746-1.56375580*k+square*(0.0020672+0.00000215*t);
    double phase=-17*sine(node);
    for (const auto& h:series)
        phase+=h.weight*factor[h.power]*sine(h.lunar*m+h.solar*s+h.twiceLatitude*f);
    double perturb=325*sine(299.77+0.107408*k-0.009173*square);
    for (const auto& a:planets) perturb+=a.weight*sine(a.angle+k*a.rate);
    const double tt=2451550.09765+29.530588853*k+
                    square*(0.0001337-0.000000150*t+0.00000000073*square)+
                    phase*1e-5+perturb*1e-6;
    return tt+0.5-deltaT(2000+(tt-2451545)/365.2425)/86400;
}
inline double solarLongitude(double midnight) {
    const double days=midnight-2451545.5;
    const double t=(days+deltaT(2000+days/365.2425)/86400)/36525;
    const double m=357.52911+t*(35999.05029-0.0001537*t);
    const double first=1.914602-t*(0.004817+0.000014*t);
    const double second=0.019993-0.000101*t;
    const double centre=first*sine(m)+second*sine(2*m)+0.000289*sine(3*m);
    return 280.46646+t*(36000.76983+0.0003032*t)+centre-0.00569-0.00478*sine(125.04-1934.136*t);
}
} // namespace calendar::sky
