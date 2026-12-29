# Korean Dangi Calendar — computational and historical model

| Field | Value |
| --- | --- |
| Stable provider ID | `dangi` |
| Resource kind | `calendar` |
| Canonical compiled name | `Korean Dangi Calendar.so` |
| Intended installation | `/System/Resources/Calendars/Korean Dangi Calendar.so` |

## Calculation

This calendar calculates new moons and solar terms locally. Month eleven contains the December solstice. When thirteen lunar months separate two solstice months, the first month without a principal solar term repeats the previous month number.

In the modern calculation the model uses UTC+8 before 1912 and UTC+9 from 1912, with UTC+8:30 from 21 March 1954 to 9 August 1961 inclusive. The older projection keeps its own historical offset rules.

The phase calculation uses the new-moon series in chapter 49 of *Astronomical Algorithms* and the [NASA estimates of TT minus UT](https://eclipse.gsfc.nasa.gov/SEcat5/deltatpoly.html). The midnight date follows from the conjunction time after conversion to local time. The provider determines the principal terms from apparent solar longitude at local midnight. Serial zero denotes the new moon in January 2000. Serials −1249 through 1262 cover 1900–2100 with a margin for the solstices. Farther from the modern interval the provider uses its extended solar and lunar longitude model.

## Navigation

Month steps include leap months. Year steps from a leap month missing in the destination year select the following ordinary month. The day is limited to the destination month length. Unsupported inputs leave caller output unchanged.

## Limits

The Korean calendar matches 55,079 daily checks from 31 January 1900 to 18 November 2050 against the KASI-based reference in this repository. See [the test record](FORENSIC-AUDIT.md) for details. Offsets are conventions of this model. Projection outside the checked range does not establish an official historical or future date.
