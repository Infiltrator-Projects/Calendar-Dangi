> Historical notes for the previous implementation at `41b9d85c1ecc`. See the [current packaging](../README.md#packaging).

# Korean Dangi Calendar packaging

Version: `VERSION`. Package: `infiltrator-calendar-dangi`.

`make release` creates two uploaded assets: a portable amd64 Debian package and a small text-only native network installer (`-native-installer.run`). GitHub supplies its automatic source ZIP separately. The installer fetches the exact provider revision and its pinned Common submodule, verifies their identities, builds locally and installs a native package; it embeds neither source archives nor binary payloads.

The aggressive installer compiles twice with GCC: instrumentation and actual provider-ABI training, then `-O3`, the compiler's local CPU target, LTO and measured PGO. Missing profile data is a build failure. Copy-regression and model-accuracy checks run during training, on the final build and after stripping. Floating-point semantics are preserved; no fast-math flag is used. Release checks compare both extracted modules with the recorded reference dates and verify navigation across the model boundaries.

The native package has version `VERSION+native1`; the generic release uses `VERSION`. Both own only `/System/Resources/Calendars/Korean Dangi Calendar.so` and one provider-owned PDF at `/System/Resources/Documentation/Calendar-Dangi.pdf`. No installer scripts, training code or source archive are installed. Provenance is retained in the Debian package control database. The package declares the required glibc and GLib versions. The module also uses the system maths library.

`Replaces: infiltrator-calendar-resources` permits dpkg to transfer this provider's existing path from the old combined package without deleting the other providers. Removing this package removes its own module and PDF; removing a consumer does not. Reinstalling the legacy combined package is not the independent upgrade path; InfiltratorOS now installs the independent providers. Common's source implementation is preserved.

The release workflow installs and tests the exact native `.run` on Ubuntu 24.04, qualifies the two uploaded artifacts, stages a draft release, verifies every remotely uploaded byte, and publishes that draft. Published releases are immutable; product changes require advancing `VERSION`. A rerun for a superseded main commit does not publish.

## Installed provider content

Only `/System/Resources/Calendars/Korean Dangi Calendar.so` and `/System/Resources/Documentation/Calendar-Dangi.pdfKorean Dangi Calendar.pdf` are installed. All engineering records remain in GitHub; Debian control fields hold native qualification metadata.

The release includes the verified `docs/GUIDE.pdf`. Maintainers refresh it from `docs/GUIDE.json` with `python3 common/tools/prepare-temporal-release.py` before committing a documentation change. Portable and native builds verify and copy the PDF directly.
