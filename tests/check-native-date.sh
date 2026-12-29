#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C LANGUAGE=en
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror -Icommon/include common/calendar-tools/provider_check.cpp -ldl -o "$work/check"
test "$#" -eq 2
for deb in "$@"; do
    root=$(mktemp -d "$work/root.XXXXXXXX")
    dpkg-deb -x "$deb" "$root"
    so="$root/System/Resources/Calendars/Korean Dangi Calendar.so"
    test -s "$so"
    dpkg-deb -f "$deb" Depends Pre-Depends > "$work/deps"
    readelf -dW "$so" >> "$work/deps"
    strings -a "$so" >> "$work/deps"
    if grep -Ei 'libicu|icu-i18n|ucal_open|udat_format' "$work/deps"; then exit 1; fi
    runner=("$work/check" "$so" "dangi" "Korean Dangi Calendar" calendar_format 2460311)
    "${runner[@]}" 5 512 true "Monday, 20 Eleventh Month gui-mao" 33
    "${runner[@]}" 5 2 false "" 0
    "${runner[@]}" 0 512 false "" 0
    # Both calendars must follow the UI language, including after switching.
    runner[5]=2461324
    LANGUAGE=en_AU "${runner[@]}" 3 512 true "bing-wu" 7
    LANGUAGE=zh_TW "${runner[@]}" 3 512 true "丙午" 6
    LANGUAGE=ko_KR "${runner[@]}" 3 512 true "병오" 6
    python3 tests/check_accuracy.py "$so" --authorities
    python3 tests/check_published_dates.py "$so"
    echo "Verified native date display and no ICU dependency in $deb"
done
