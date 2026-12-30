// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "core.hpp"
#include <atomic>
namespace calendar::sky {
inline constexpr double rad=0.01745329251994329577;

// Only finite angles from the bounded ephemeris enter these functions.
// Reduce in degrees before converting to radians so that whole revolutions
// (including large negative ones) do not contribute a phase error.
constexpr Day floorDay(double x) {
    const Day i=static_cast<Day>(x);
    return i-(x<i);
}
constexpr double signedAngle(double a) { return a-360*floorDay(a/360+0.5); }
struct Pair { double s, c; };
constexpr Pair circle(double angle) {
    const auto quadrant=floorDay(angle/90+0.5);
    const double x=(angle-90*quadrant)*rad;
    const double z=-x*x;
    // Interleaved sine and cosine Taylor series for |x| <= pi/4.
    double s=1, c=1;
    for (int i=18;i>=2;i-=2) {
        s=1+s*z*(1.0/(i*(i+1)));
        c=1+c*z*(1.0/(i*(i-1)));
    }
    s*=x;
    switch (wrap(quadrant,4)) {
        case 0: return {s,c};
        case 1: return {c,-s};
        case 2: return {-s,-c};
        default:return {-c,s};
    }
}
constexpr double sine(double a) { return circle(a).s; }
constexpr double cosine(double a) { return circle(a).c; }
constexpr double direction(double y,double x) {
    // Both arguments are projections of a nonzero vector. Fold to pi/8.
    const double a=x<0 ? -x : x, b=y<0 ? -y : y;
    const double slope=a>b ? b/a : a/b;
    const bool diagonal=slope>0.41421356237309505;
    const double t=diagonal ? (slope-1)/(slope+1) : slope;
    double sum=0;
    for (int i=41;i>=1;i-=2) sum=1.0/i-t*t*sum;
    double angle=(diagonal ? 45.0 : 0.0)+t*sum/rad;
    if (a<=b) angle=90-angle;
    if (x<0) angle=180-angle;
    return y<0 ? -angle : angle;
}
static_assert(sine(90)==1 && cosine(-180)==-1 && direction(1,-1)==135);

// A call site owns one small direct-mapped table. Signed keys and results
// fit in 32 bits. A single atomic holds both, so a collision only causes a
// recalculation and readers never see a key paired with another value.
template<unsigned N,typename Calculate>
inline Day memo(Day key, Calculate compute) {
    if constexpr (std::atomic<uint64_t>::is_always_lock_free) {
        static constinit std::atomic<uint64_t> entries[N]{};
        const auto tag=static_cast<uint64_t>(key+10000000);
        auto& slot=entries[tag%N];
        const auto pair=slot.load(std::memory_order_relaxed);
        if ((pair>>32)==tag) return static_cast<int32_t>(pair);
        const Day result=compute();
        slot.store((tag<<32)|static_cast<uint32_t>(result),std::memory_order_relaxed);
        return result;
    }
    return compute();
}
} // namespace calendar::sky
