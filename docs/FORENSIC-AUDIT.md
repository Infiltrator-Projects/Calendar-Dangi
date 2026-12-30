> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Korean Dangi Calendar verification

The Korean calendar matches 55,079 daily checks from 31 January 1900 to 18 November 2050 against the KASI-based reference in this repository.

The reference dates in `tests/published-months.json` are separate from the calculations. Run `make audit-authorities` for the focused authority checks and the full daily comparison. Release qualification repeats these checks on both the portable package and the native build after extraction.

| Check | Cases per module |
| --- | ---: |
| Daily fields | 55,079 |
| Period start and navigation | 40,827 |
| Numeric day display | 3,731 |
| Consecutive months from 1880 through 2119 | 2,969 |

The continuity checks cover both transitions between the phase series and the extended projection. They verify 29 or 30 days per month, reverse navigation, day numbering, period start and zero-step identity. They test internal consistency outside the published date range. See [the model](MODEL.md) for its limits.

The root audit JSON preserves the earlier October assessment of the previous implementation.
