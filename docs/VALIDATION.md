> Historical notes for the previous implementation at `41b9d85c1ecc`. See the [current build and test](../README.md#build-and-test).

# Korean Dangi Calendar — copy validation

## Completed checks

- [x] Record Common 1.19.78 source revision `8d60662114e3052380f6f88ad3cacd9732ae7131` and original/copy file hashes.
- [x] Copy the selected `dangi` provider and the supporting definitions and headers it needs; retain Common unchanged.
- [x] Build the canonical `Korean Dangi Calendar.so` independently with strict C11 warnings treated as errors.
- [x] Verify metadata, callback ABI, stable identity, canonical name and the two exported entry points.
- [x] Match the original provider across **883** applicable callback observations, including invalid inputs and boundaries.
- [x] Retain **84** focused baseline fixtures; run them with `make check`.
- [x] Pass Common's existing module tests against the complete copied resource set: 6 calendar tests and 16 clock tests.

The comparison verifies that splitting and copying the code preserved the existing behaviour. Model and historical-reference claims remain limited to [MODEL.md](MODEL.md) and the original evidence; these are not newly independently proved by comparing an implementation with its origin.

## Remaining qualification

- [ ] Add independent historical/reference evidence beyond the preserved model audit where required.
- [ ] Qualify other compiler, operating-system, runtime and architecture baselines.
- [ ] Add and qualify standalone release CI if independent releases are requested.
- [ ] Create and test an independent package/installer, including upgrade/removal and any coordinated package ownership transition.
- [ ] Test actual installed consumer discovery through the native resource directory.
- [ ] Publish only artifacts from an explicitly qualified release state.

No Common files are removed or modified by this copy. See [source record](../SOURCE.md) and [machine-readable results](../VALIDATION-RESULTS.json) for exact evidence and host limitations.

## Current chronology

This calendar calculates new moons and solar terms locally. Month eleven contains the December solstice. When thirteen lunar months separate two solstice months, the first month without a principal solar term repeats the previous month number.

The Korean calendar matches 55,079 daily checks from 31 January 1900 to 18 November 2050 against the KASI-based reference in this repository. Run `make audit-authorities` for the full comparison. The copy records above describe the original extraction.
