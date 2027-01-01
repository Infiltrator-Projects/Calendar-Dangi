# Korean Dangi Calendar

Korean lunisolar dates use local civil days for conjunctions and solar terms. A change of meridian can place a conjunction on a different day from the corresponding Chinese calendar. Seollal is the first day of the first lunar month. Dangi can also mean an era count from Dangun. This module instead exposes the sexagenary year and a cycle number.

The InfiltratorOS calendar resource `dangi` implements the rules in the [Korean Dangi Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=20) from page 20
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Korean Dangi Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The offline table is a transcription of the project’s KASI-based Korean month records. Its provenance points to korean-lunar-calendar 0.4.0. Historical offsets are model assumptions. The rows represent published evidence within their stated dates. The astronomical projection is a separate specification.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Korean Dangi.so` and `/System/Resources/Manuals/Calendars/Korean Dangi.pdf`. The package identifier remains `calendar-dangi`.
