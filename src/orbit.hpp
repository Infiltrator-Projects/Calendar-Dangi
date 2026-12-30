// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "angles.hpp"
namespace calendar::sky {
constexpr double tropical=365.242191;
constexpr double reference=2451550.76;
constexpr double synodic=360/(13.1763966-360/tropical);
constexpr Day estimate(Day j) { return floorDay((j-reference)/synodic); }

// The extended projection uses a low-eccentricity solar ellipse. Newton
// iteration in degrees solves E - e sin(E) = M, then we project the orbit
// onto the ecliptic. The annual term is also used in the lunar theory.
struct Sun { double longitude, annual; };
inline Sun solar(double instant) {
    constexpr double eccentricity=0.016713;
    const double mean=signedAngle((instant-2447892)*(360/tropical)+279.403303-282.768422);
    double e=mean;
    for (int i=0;i<3;++i) {
        auto [s,c]=circle(e);
        e-=(e-mean-eccentricity*s/rad)/(1-eccentricity*c);
    }
    auto [s,c]=circle(e);
    constexpr double minor=__builtin_sqrt(1-eccentricity*eccentricity);
    return {282.768422+direction(minor*s,c-eccentricity),sine(mean)};
}
inline double separation(double instant) {
    const auto [sun,annual]=solar(instant);
    const double days=instant-2447892;
    const double mean=signedAngle(318.351648+13.1763966*days);
    const double perigee=signedAngle(36.340410+0.1114041*days);
    const double evection=1.2739*sine(mean+perigee-2*sun);
    const double anomaly=mean-perigee+evection-0.5558*annual;
    const double centre=6.2886*sine(anomaly)+0.214*sine(2*anomaly);
    const double argument=mean+evection+centre-0.1858*annual;
    const double node=signedAngle(318.510107-0.0529539*days-0.16*annual);
    const auto [s,c]=circle(argument+0.6583*sine(2*(argument-sun))-node);
    return signedAngle(direction(s*cosine(5.145366),c)+node-sun);
}

// The search stays near the rising crossing. Opposition introduces an
// unrelated discontinuity half a synodic month away.
template<class Zone>
inline Day midnightAfter(Day k,Zone zone) {
    Day a=floorDay(reference+k*synodic)-4;
    for (int step=4;step;step/=2) {
        const Day j=a+step;
        if (separation(j-zone(j))<0) a=j;
    }
    return a+1;
}
} // namespace calendar::sky
