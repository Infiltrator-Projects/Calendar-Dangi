> Historical notes for the previous implementation at `41b9d85c1ecc`. See the [current design](../README.md#design).

# Korean Dangi Calendar

This repository owns the calendar calculations, civil time offsets, month navigation and localised text. The same date fields drive the five display formats. The pinned Common submodule supplies the public interface and general utilities. No other calendar is consulted.

The phase series in `src/conjunction.h` uses the serial number of a new moon. The provider computes the civil day and month number in `src/provider.c`. A bounded cache stores recent results on platforms with native 64-bit atomics. Reference months remain under `tests/` and are never read by the installed module.
