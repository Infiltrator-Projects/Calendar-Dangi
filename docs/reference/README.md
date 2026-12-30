# Korean Dangi Calendar · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

Korean lunisolar dates use local civil days for conjunctions and solar terms. A change of meridian can place a conjunction on a different day from the corresponding Chinese calendar. Seollal is the first day of the first lunar month. Dangi can also mean an era count from Dangun. This module instead exposes the sexagenary year and a cycle number.

## Construction and inverse conversion

Number each conjunction by k from January 2000. The first day belongs to the civil date containing the conjunction. Find the lunar months containing consecutive December solstices. Their serial difference must be 12 or 13. Anchor the first at 11. For 13 months repeat the preceding number at the first subsequent month without a principal term and set special only on that second occurrence. Compare floor(solar longitude/30) modulo 12 at the two local midnights that delimit the month. Equal sectors indicate a missing term. A term on the next conjunction date belongs to the next month.

Starting with solstice year G, increment the civil year label Y at month 1. Return year 1+((Y+2636) mod 60) and auxiliary 1+floor((Y+2636)/60). Invert as 60(auxiliary−1)+year−1−2636. For period steps advance physical lunations. For year steps find the same number and leap identity in the target year. An absent leap occurrence moves to the following regular month. Clamp day 30 where necessary.

Use UTC+8 before 2413926, +7 on [2413926,2414291), +8 until 2419403, +9 thereafter except +8½ on [2434823,2437522). For a modern conjunction select the band by the integer part of its UT midnight coordinate. Solar terms use the local-date band. These are the adopted projection offsets.

## Worked example

10 February 2024 starts regular month 1. The year count is 2024+2636=4660, giving cycle 78 and position 41. Zero-based index 40 selects stem 0 and branch 4, jia-chen. Inverting from 78 and 41 gives 2024. The five fields together distinguish dates that would share a label after sixty years.

## Scope and uncertainty

The offline table is a transcription of the project’s KASI-based Korean month records. Its provenance points to korean-lunar-calendar 0.4.0. Historical offsets are model assumptions. The rows represent published evidence within their stated dates. The astronomical projection is a separate specification.

### Local almanac

[almanac.txt](almanac.txt) is a space-separated, chronological ledger. Each line contains the start JDN, lunar civil year, numbered month, leap flag (0 or 1) and length. The initial or final period may extend outside the published comparison range. Use only days within the stated comparison interval as authority cases. Verify that the next start equals this start plus length. A mismatch is a data error.

SHA-256 `765d425235f3079cef397f33843c573843103e038f012b41b9184c162d00f1e3`

The Korean dataset retains its [licence notice](Korean-data-LICENSE.txt).

## Display conventions

The year string concatenates stem and branch, inserting a hyphen only in romanisation. The two indices are (year−1) mod 10 and (year−1) mod 12. Prefix an extra month with Leap and a space, 闰 or 윤 as appropriate. Chinese concatenates the cyclic year, 年, the month label, the day number and 日, Korean uses year년 month day일. Full East Asian forms add a space then weekday. English puts weekday first.

### Ordered vocabulary and tables

| Set | Values in calendar order |
| --- | --- |
| English months | First Month, Second Month, Third Month, Fourth Month, Fifth Month, Sixth Month, Seventh Month, Eighth Month, Ninth Month, Tenth Month, Eleventh Month, Twelfth Month |
| English weekdays | Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday |
| English stems | jia, yi, bing, ding, wu, ji, geng, xin, ren, gui |
| English branches | zi, chou, yin, mao, chen, si, wu, wei, shen, you, xu, hai |
| English intercalation | Leap  |
| Chinese months | 正月, 二月, 三月, 四月, 五月, 六月, 七月, 八月, 九月, 十月, 冬月, 腊月 |
| Chinese weekdays | 星期一, 星期二, 星期三, 星期四, 星期五, 星期六, 星期日 |
| Chinese stems | 甲, 乙, 丙, 丁, 戊, 己, 庚, 辛, 壬, 癸 |
| Chinese branches | 子, 丑, 寅, 卯, 辰, 巳, 午, 未, 申, 酉, 戌, 亥 |
| Chinese intercalation | 闰 |
| Korean months | 정월, 이월, 삼월, 사월, 오월, 유월, 칠월, 팔월, 구월, 시월, 동짓달, 섣달 |
| Korean weekdays | 월요일, 화요일, 수요일, 목요일, 금요일, 토요일, 일요일 |
| Korean stems | 갑, 을, 병, 정, 무, 기, 경, 신, 임, 계 |
| Korean branches | 자, 축, 인, 묘, 진, 사, 오, 미, 신, 유, 술, 해 |
| Korean intercalation | 윤 |

Language tags recognised by the embedded selector include zh, ko, en.

## Day numbers and arithmetic

Use J for the integral Julian day number of the local civil date. Astronomical JD changes its integer at noon. On an already selected civil time axis J=floor(JD+0.5). At UTC midnight on 1 January 1970 JD=2440587.5, so J=2440588. A different civil offset can select a neighbouring date. The provider receives J after this choice. It never changes the underlying event instant.

For positive divisor b define div(a,b)=floor(a/b) and mod(a,b)=a−b×div(a,b). Thus div(−1,7)=−1 and mod(−1,7)=6. Correct a negative machine remainder before using it as an array index. The seven-day civil weekday index is J mod 7, where Monday is zero. Check the alignment at J=2451545, Saturday 1 January 2000. A proposal with days outside the week needs its own weekday rule.

### Gregorian and Julian coordinates

For astronomical year Y, count t=Y−1 complete years from the start of year 1. Year 0 means 1 BCE. Define the two January starts below.

```text
Gregorian = 1721426 + 365t + div(t,4) − div(t,100) + div(t,400)
Julian    = 1721424 + 365t + div(t,4)
```

Gregorian intercalation keeps multiples of four except centuries indivisible by 400. Julian keeps every multiple of four. A common year uses month lengths 31,28,31,30,31,30,31,31,30,31,30,31. Its month offsets are 0,31,59,90,120,151,181,212,243,273,304,334. Add one after February in a long year, then add day minus one. Validate month and day before doing the addition. The same formulas work on either side of the era with floor division.

### Inverting a monotone sequence

For a start function A, find y with A(y)≤J<A(y+1). Bracket the solution by doubling a signed interval about a known epoch or use whole cycles. Bisect until adjacent. Then subtract the selected start and walk the lengths in chronological order. If the remainder equals a period length, move to the next period. For nonuniform year labels, solve in the underlying coordinate and apply the era or cyclical transformation last.

```text
while upper − lower > 1
    middle ← lower + floor((upper − lower) / 2)
    if A(middle) ≤ J then lower ← middle else upper ← middle
remainder ← J − A(lower)
for each existing period in chronological order
    if remainder < length then return period, remainder + first_day
    remainder ← remainder − length
reject inconsistent evidence
```

Compute in checked arithmetic. On wide year domains avoid forming a product before range checks. In particular guard subtraction from the minimum signed day and shifting past the last representable period. Results outside the stated domain do not wrap.

### Navigation

For a fixed number N of chronological periods, let k be the zero-based chronological position. For a move of a periods compute z=k+a, carry div(z,N) years and select mod(z,N). For variable calendars step a serial month index or look up the adjoining year. Keep the source ordinal day, capped at the target length. A zero displacement preserves the original J exactly. A year move preserves the named period except where the profile specifies a missing period. A clamped move can lose information, so a round trip is guaranteed only if no day was clipped and no leap identity was lost.

Public fields are year, month, day, auxiliary and special in that order. Unless the chapter overrides them, months and days start at one, auxiliary is zero and special is false. Find the period start by subtracting day minus its origin. A week, festival or unnumbered interval can change the interpretation. The ABI directly exposes J to fields, formatting, period start, period movement and year movement. The inverse algorithm above is also useful for constructing test evidence.

## Extended orbital calculation

Use the midnight coordinate t=JD+0.5, whose integer part represents the UTC civil day. In this section all trig inputs and outputs are degrees. Define wrap(a)=a−360floor(a/360+0.5), giving [−180°,180°). Let P=365.242191, u=t−2447892 and e=0.016713.

1. Calculate M=wrap(360u/P+279.403303−282.768422). Starting with E=M, apply three Newton steps E←E−(E−M−e sin(E)/r)/(1−e cos(E)). Define solar longitude S=282.768422+atan2(√(1−e²)sin(E),cos(E)−e).
2. Set L=wrap(318.351648+13.1763966u), p=wrap(36.340410+0.1114041u). Evection V=1.2739 sin(L+p−2S). The adjusted anomaly A=L−p+V−0.5558 sin(M).
3. Compute B=L+V+6.2886 sin(A)+0.214 sin(2A)−0.1858 sin(M). Let N=wrap(318.510107−0.0529539u−0.16 sin(M)). The lunar argument F=B+0.6583 sin(2(B−S))−N.
4. The signed elongation is wrap(atan2(sin(F)cos(5.145366),cos(F))+N−S). Search for a negative to nonnegative transition close to zero. The wrap at opposition crosses in the opposite direction.

For lunation k use nominal start 2451550.76+k×360/(13.1763966−360/P). Begin four days before its floor. At trial steps 4, 2, 1 days advance the lower bound by that step if elongation at the trial midnight minus its zone fraction is negative. Return the lower bound plus one. UTC uses zero zone. The event’s containing local date is the preceding day in this discrete scheme. To find k from a date, floor the inverse nominal expression and verify the neighbouring starts. A computed month lasting outside 29–30 days requires investigation.

## Modern lunar and solar series

For k from −1249 through 1262 use the following conjunction series in place of the extended calculation. Its phase reference is January 2000. In the equations, powers are ordinary powers and all angles in sine and cosine terms use degrees. Let T=k/1236.85.

```text
E = 1 − 0.002516 T − 0.0000074 T²
L = 201.5643 + 385.81693528 k + 0.0107582 T² + 0.00001238 T³ − 0.000000058 T⁴
S = 2.5534 + 29.10535670 k − 0.0000014 T² − 0.00000011 T³
F = 2 (160.7108 + 390.67050284 k − 0.0016118 T² − 0.00000227 T³ + 0.000000011 T⁴)
Ω = 124.7746 − 1.56375580 k + 0.0020672 T² + 0.00000215 T³
J = 2451550.09765 + 29.530588853 k + 0.0001337 T² − 0.000000150 T³ + 0.00000000073 T⁴
```

For each harmonic row (w,l,s,f,p) sum w E^p sin(lL+sS+fF), beginning with −17 sin(Ω). Multiply this sum by 10⁻⁵ days. For each planetary row (w,a,b) add w sin(a+bk) to 325 sin(299.77+0.107408k−0.009173T²). Multiply that second sum by 10⁻⁶ days. Add both to J to get the dynamical instant J′. The civil UTC coordinate is J′+0.5−ΔT(2000+(J′−2451545)/365.2425)/86400. Add the location’s fractional-day offset and floor.

### Coefficient ledger

```text
Harmonic terms, w l s f p
-40720 1 0 0 0
17241 0 1 0 1
1608 2 0 0 0
1039 0 0 1 0
739 1 -1 0 1
-514 1 1 0 1
208 0 2 0 2
-111 1 0 -1 0
-57 1 0 1 0
56 2 1 0 1
-42 3 0 0 0
42 0 1 1 1
38 0 1 -1 1
-24 2 -1 0 1
-7 1 2 0 0
4 2 0 -1 0
-4 0 3 0 0
3 1 1 -1 0
3 2 0 1 0
-3 1 1 1 0
2 1 -1 1 0
-2 1 -1 -1 0
-2 3 1 0 0
2 4 0 0 0
Planetary terms, w a b
165 251.88 0.016321
164 251.83 26.651886
126 349.42 36.412478
110 84.66 18.206239
62 141.74 53.303771
60 207.14 2.453732
56 154.84 7.306860
47 34.52 27.261239
42 207.19 0.121824
40 291.34 1.844379
37 161.72 24.198154
35 239.56 25.513099
23 331.55 3.592518
```

### Rotation correction and principal terms

For fractional year y use the first row with y below its end. In each row evaluate the coefficients left to right in ascending powers of y minus the origin. The result is seconds. Fractions in the table are exact.

```text
end   origin   coefficients
1920  1900    −2.79  1.494119 −0.0598939  0.0061966 −0.000197
1941  1920    21.20  0.84493  −0.0761     0.0020936
1961  1950    29.07  0.407    −1/233      1/2547
1986  1975    45.45  1.067    −1/260     −1/718
2005  2000    63.86  0.3345   −0.060374   0.0017275 0.000651814 0.00002373599
2050  2000    62.92  0.32217   0.005589
```

For later y within this series use −20+0.0032(y−1820)²−0.5628(2150−y). For a local midnight J in [2414600,2488900) form d=J−zone(J)−2451545.5 and T=(d+ΔT(2000+d/365.2425)/86400)/36525. The solar longitude is given below. Outside that window use S from the extended orbital calculation.

```text
M = 357.52911 + 35999.05029 T − 0.0001537 T²
C = (1.914602 − 0.004817 T − 0.000014 T²) sin(M)
  + (0.019993 − 0.000101 T) sin(2M) + 0.000289 sin(3M)
λ = 280.46646 + 36000.76983 T + 0.0003032 T² + C
  − 0.00569 − 0.00478 sin(125.04−1934.136 T)
```

Locate the December solstice of year G near 2451900.5+(G−2000)×365.242191. Start at the floor minus eight days and test steps 8, 4, 2, 1. Advance when wrap(λ−270)<0. The final lower day gives the solstice month. To invert a named month, select the solstice span beginning in G for 11 and 12, or G−1 for 1 through 10. Enumerate the span and match year, month and special flag. Never collapse both occurrences of an intercalated number.

### Numerical construction without a maths library

Use radians for trigonometric arguments unless an angle is explicitly given in degrees. Let r=π/180, with π≈3.14159265358979323846. Keep at least binary64 precision, reduce angles before conversion to radians and disable automatic contraction when matching the published arithmetic. Retain extra precision for phase offsets. Round only at the stated boundaries.

For sine and cosine in degrees, subtract the nearest multiple of 90°. If the reduced radian angle is x, start with sin term x and cos term 1. For n=1…9 multiply the preceding terms respectively by −x²/((2n)(2n+1)) and −x²/((2n−1)(2n)). Sum each series. Restore the quadrant by repeatedly replacing (sin,cos) with (cos,−sin) for each quarter turn modulo four. Magnitude is at most π/4 before summing.

For atan2(y,x), divide the smaller absolute component by the larger. If that ratio t exceeds √2−1, substitute (t−1)/(t+1) and add π/4 to the arctangent afterwards. Evaluate the alternating odd series t−t³/3+t⁵/5… through degree 41. Undo a swapped axis with π/2 minus the angle and use the original signs for the quadrant. Reject a zero vector. For acos(c) use atan2(√((1−c)(1+c)),c). For nonnegative square roots scale by powers of four into [1,4), iterate u←(u+x/u)/2 from 2 until stable, then restore the corresponding powers of two. Return zero directly at zero.

The chosen approximations define reproducible software readings. Numerical agreement to an output unit does not establish equal accuracy against a measured sky. Compare the displayed unit exactly for the selected model. Track observed or tabulated errors separately, especially at a calendar midnight or a grazing horizon.

## Provider interface

The module is `Korean Dangi Calendar.so`. Its stable identifier is `dangi`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_calendar.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `40229eeab44333eb49039826aca43e6e70e5259b`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_calendar_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 1. Set ID, exact display name `Korean Dangi Calendar` and the flags below. Use the same ID in the callback table. Keep the calendar symbols unversioned.

The inclusive input interval is **-97559412 to 102440587 JDN**. Representability and historical evidence have different limits. The three clock capability flags are false. The table stores size, version, calendar ID, fields_from_jdn, format, period_start, add_periods and add_years. Every callback starts with self and signed 64-bit JDN. Return fields through a pointer to signed 64-bit year, three signed 32-bit fields month, day, auxiliary, and a boolean special, in order. The last three operations output a signed 64-bit JDN. The two movement calls take a signed 32-bit delta before that pointer.

Format takes a date part after JDN, then destination, capacity and optional length. The public codes are 1 day, 2 month, 3 year, 4 short and 5 full. Reject code zero and unsupported parts. Use the part’s label alone for a component. For the ordinary English form write day, month, year separated by spaces. Full prepends the weekday, comma and space.

Read a language list in the order LANGUAGE, LC_ALL, LC_MESSAGES, LANG where supported. Scan complete tokens with region or encoding suffixes. Prefer the explicit local vocabulary when matched. Use the English fallback if no supported selection exists. For a host-supplied name accept only a nonempty, bounded and valid UTF-8 string. In the C locale use the English names. The optional weak host hooks are getenv and nl_langinfo where applicable. A missing hook must leave the fallback usable.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

The independent [period generator](../../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **55,079 consecutive days**, JDN 2415051 through 2470129, in 1,866 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2460351. The full English face must be `Saturday, 1 First Month jia-chen`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Korea Astronomy and Space Science Institute · lunar and solar calendar](<https://astro.kasi.re.kr/life/pageView/5?search_month=12&search_year=2026>)
- [Hong Kong Observatory · lunar calendar and conversion](<https://www.hko.gov.hk/en/gts/time/calendarinfo.htm>)
- [Hong Kong Observatory · stems and branches](<https://www.hko.gov.hk/en/gts/time/stemsandbranches.htm>)
- Jean Meeus, *Astronomical Algorithms*, second edition, chapters 25, 27 and 49. Coefficients and evaluation order appear in the calculation chapter.
- [NASA · piecewise rotation correction](<https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html>)
- [KASI-based Korean month records](<https://github.com/usingsky/korean_lunar_calendar_py>)
- [US Naval Observatory · absolute day conversion](<https://aa.usno.navy.mil/faq/JD_formula.html>)
