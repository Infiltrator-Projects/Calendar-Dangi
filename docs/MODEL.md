# Korean Dangi Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Korean lunisolar dates use local civil days for conjunctions and solar terms. A change of meridian can place a conjunction on a different day from the corresponding Chinese calendar. Seollal is the first day of the first lunar month. Dangi can also mean an era count from Dangun. This module instead exposes the sexagenary year and a cycle number.

Number each conjunction by k from January 2000. The first day belongs to the civil date containing the conjunction. Find the lunar months containing consecutive December solstices. Their serial difference must be 12 or 13. Anchor the first at 11. For 13 months repeat the preceding number at the first subsequent month without a principal term and set special only on that second occurrence. Compare floor(solar longitude/30) modulo 12 at the two local midnights that delimit the month. Equal sectors indicate a missing term. A term on the next conjunction date belongs to the next month.

Starting with solstice year G, increment the civil year label Y at month 1. Return year 1+((Y+2636) mod 60) and auxiliary 1+floor((Y+2636)/60). Invert as 60(auxiliary−1)+year−1−2636. For period steps advance physical lunations. For year steps find the same number and leap identity in the target year. An absent leap occurrence moves to the following regular month. Clamp day 30 where necessary.

Use UTC+8 before 2413926, +7 on [2413926,2414291), +8 until 2419403, +9 thereafter except +8½ on [2434823,2437522). For a modern conjunction select the band by the integer part of its UT midnight coordinate. Solar terms use the local-date band. These are the adopted projection offsets.
