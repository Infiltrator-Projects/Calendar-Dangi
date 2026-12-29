# Korean Dangi Calendar — source copy record

This repository now contains its own implementation of provider `dangi`, its required supporting C code and headers, a one-provider build, and copy-regression fixtures.

## Origin and scope

- **Source:** [Libraries/Common 1.19.78](https://github.com/Infiltrator-Projects/Libraries/tree/8d60662114e3052380f6f88ad3cacd9732ae7131).
- **Source revision:** `8d60662114e3052380f6f88ad3cacd9732ae7131`.
- **Original entry:** `resources/temporal/src/calendars/native-calendar.c`.
- **Local entry:** `src/provider.c`.
- **Output:** `Korean Dangi Calendar.so`.
- **Native resource path:** `/System/Resources/Calendars/Korean Dangi Calendar.so`.
- **Original Common code:** retained unchanged. The original extraction was a copy, not a removal. Independent packaging now transfers only this installed module through dpkg; Common source remains retained.

The current build links the pinned Common archive for shared functions. The chronology and formatting live in this repository.

Public Common ABI headers retain compatibility declarations. Those declarations do not install or implement the other providers. The built module exports only its metadata entry and its `calendar` operation-table entry. Existing notices and the original GPL license are retained.

`SOURCE-MANIFEST.json` records original paths, original/copy hashes, selected definitions and the build configuration. Its hashes identify this initial extraction; later local edits legitimately change the copied hashes.

## Build and check

Use a C11 compiler, GNU Make, Python 3 and pkg-config. The provider requires the GLib development files.

```sh
make
make check
```

The build directly creates `build/Korean Dangi Calendar.so`. Independent release and installation tools are now copied into this repository; see `docs/PACKAGING.md`.

## Recorded checks

- Independent build with strict C11 warnings treated as errors.
- Metadata, stable ID, canonical name, callback ABI and export checks.
- **883** observations matched the original Common-built provider, including applicable conversion, formatting, navigation, timing and invalid-input cases.
- **84** provider-specific regression fixtures are retained under `tests/`.
- Common's existing calendar and clock module suites passed against the complete set of 54 independently built copies: **6 calendar tests and 16 clock tests**.

See `VALIDATION-RESULTS.json` for the tested host and exact source revision. This verifies the copy against the existing implementation; it is not an additional historical-fidelity audit or a cross-platform release qualification.

## Current chronology

This calendar calculates new moons and solar terms locally. Month eleven contains the December solstice. When thirteen lunar months separate two solstice months, the first month without a principal solar term repeats the previous month number.

The Korean calendar matches 55,079 daily checks from 31 January 1900 to 18 November 2050 against the KASI-based reference in this repository. Run `make audit-authorities` for the full comparison. The copy records above describe the original extraction.
