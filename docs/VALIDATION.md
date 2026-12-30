# Korean Dangi Calendar · validation

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The independent [period generator](../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **55,079 consecutive days**, JDN 2415051 through 2470129, in 1,866 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2460351. The full English face must be `Saturday, 1 First Month jia-chen`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.
