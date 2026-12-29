// SPDX-License-Identifier: GPL-3.0-or-later
// The phase argument counts new moons from January 2000. This evaluation
// is confined to the modern interval. All angles below are in degrees.
#ifndef LOCAL_LUNISOLAR_ASTRONOMY_H
#define LOCAL_LUNISOLAR_ASTRONOMY_H

// TT minus UT in seconds. Piecewise estimates from the NASA eclipse canon.
static double rotation_delay(double y)
{
    if (y < 1920.0) {
        const double u = y - 1900.0;
        return -2.79 + u * (1.494119 + u * (-0.0598939 + u * (0.0061966 - 0.000197 * u)));
    }
    if (y < 1941.0) {
        const double u = y - 1920.0;
        return 21.20 + u * (0.84493 + u * (-0.076100 + 0.0020936 * u));
    }
    if (y < 1961.0) {
        const double u = y - 1950.0;
        return 29.07 + u * (0.407 + u * (u / 2547.0 - 1.0 / 233.0));
    }
    if (y < 1986.0) {
        const double u = y - 1975.0;
        return 45.45 + u * (1.067 + u * (-1.0 / 260.0 - u / 718.0));
    }
    const double t = y - 2000.0;
    if (y < 2005.0)
        return 63.86 + t * (0.3345 + t * (-0.060374 + t * (0.0017275 +
            t * (0.000651814 + 0.00002373599 * t))));
    if (y < 2050.0) return 62.92 + t * (0.32217 + 0.005589 * t);
    return -20.0 + 0.0032 * (y - 1820.0) * (y - 1820.0) - 0.5628 * (2150.0 - y);
}

// New-moon phase series (Astronomical Algorithms, ch. 49).
static double conjunction_tt(double k)
{
    const double t = k / 1236.85, t2 = t * t;
    const double sun = 2.5534 + 29.10535670*k - t2 * (0.0000014 + 0.00000011*t);
    const double moon = 201.5643 + 385.81693528*k +
        t2 * (0.0107582 + t * (0.00001238 - 0.000000058*t));
    const double latitude = 160.7108 + 390.67050284*k +
        t2 * (-0.0016118 + t * (-0.00000227 + 0.000000011*t));
    const double node = 124.7746 - 1.56375580*k + t2 * (0.0020672 + 0.00000215*t);
    const double e = 1.0 - t * (0.002516 + 0.0000074*t);
    const double f = 2.0 * latitude;
    const double phase = 2451550.09765 + k * 29.530588853 +
        t2 * (0.0001337 + t * (-0.000000150 + 0.00000000073*t));
    const double correction =
        -0.40720*sine_deg(moon) + 0.17241*e*sine_deg(sun) +
         0.01608*sine_deg(2*moon) + 0.01039*sine_deg(f) +
         0.00739*e*sine_deg(moon-sun) - 0.00514*e*sine_deg(moon+sun) +
         0.00208*e*e*sine_deg(2*sun) - 0.00111*sine_deg(moon-f) -
         0.00057*sine_deg(moon+f) + 0.00056*e*sine_deg(2*moon+sun) -
         0.00042*sine_deg(3*moon) + 0.00042*e*sine_deg(sun+f) +
         0.00038*e*sine_deg(sun-f) - 0.00024*e*sine_deg(2*moon-sun) -
         0.00017*sine_deg(node) - 0.00007*sine_deg(moon+2*sun) +
         0.00004*(sine_deg(2*moon-f) - sine_deg(3*sun)) +
         0.00003*(sine_deg(moon+sun-f) + sine_deg(2*moon+f) - sine_deg(moon+sun+f)) +
         0.00002*(sine_deg(moon-sun+f) - sine_deg(moon-sun-f) -
                  sine_deg(3*moon+sun) + sine_deg(4*moon));
    static const struct { double magnitude, origin, rate; } perturbations[] = {
        {165, 251.88, 0.016321}, {164, 251.83, 26.651886}, {126, 349.42, 36.412478},
        {110, 84.66, 18.206239}, {62, 141.74, 53.303771}, {60, 207.14, 2.453732},
        {56, 154.84, 7.306860}, {47, 34.52, 27.261239}, {42, 207.19, 0.121824},
        {40, 291.34, 1.844379}, {37, 161.72, 24.198154}, {35, 239.56, 25.513099},
        {23, 331.55, 3.592518}
    };
    double extra = 325 * sine_deg(299.77 + 0.107408*k - 0.009173*t2);
    for (size_t i = 0; i < G_N_ELEMENTS(perturbations); ++i)
        extra += perturbations[i].magnitude *
                 sine_deg(perturbations[i].origin + k * perturbations[i].rate);
    return phase + correction + extra * 1e-6;
}

static double apparent_sun(double midnight)
{
    const double y = 2000.0 + (midnight - 2451545.5) / 365.2425;
    const double t = (midnight - 2451545.5 + rotation_delay(y) / 86400.0) / 36525.0;
    const double m = 357.52911 + t * (35999.05029 - 0.0001537*t);
    const double centre = (1.914602 - t * (0.004817 + 0.000014*t)) * sine_deg(m) +
        (0.019993 - 0.000101*t) * sine_deg(2*m) + 0.000289 * sine_deg(3*m);
    return 280.46646 + t * (36000.76983 + t * 0.0003032) + centre -
           0.00569 - 0.00478 * sine_deg(125.04 - 1934.136*t);
}
#endif
