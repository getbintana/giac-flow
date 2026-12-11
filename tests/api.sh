#!/usr/bin/env bash
# The C API's checks: its tests (giac-flow-test), the server answering JSON
# only, and the shared library exporting the gf_* functions and nothing
# else.  Runs on Linux, macOS and Windows (MSYS2).
#
#   tests/api.sh [build-dir]
#
# SPDX-License-Identifier: GPL-3.0-or-later
set -u
BUILD=${1:-build}
EXE=""
system=$(uname -s)
case "$system" in MINGW*|MSYS*|CYGWIN*) EXE=.exe ;; esac
passed=0
failed=0
ok() { echo "ok    $1"; passed=$((passed + 1)); }
fail() { echo "FAIL  $1"; failed=$((failed + 1)); }

# the C API's own tests
out=$("$BUILD/giac-flow-test$EXE" 2>&1 | tr -d '\r')
summary=$(printf '%s\n' "$out" | grep '^api:')
printf '%s\n' "$out" | grep '^FAIL' | while IFS= read -r line; do echo "      $line"; done
case "$summary" in
    *", 0 failed") ok "giac-flow-test: ${summary#api: }" ;;
    *) fail "giac-flow-test: ${summary:-did not finish}" ;;
esac

# the server: one JSON answer per request, nothing else on stdout
answers=$(printf '%s\n' \
    '{"op":"steps","expr":"integrate(x*sin(x),x)"}' \
    '{"op":"eval","expr":"read(\"/etc/hostname\")"}' \
    'not json' \
    '{"op":"eval","expr":"2+2"}' | "$BUILD/giac-flow-server$EXE" | tr -d '\r')
lines=$(printf '%s\n' "$answers" | grep -c .)
json=$(printf '%s\n' "$answers" | grep -c '^{"')
if [ "$lines" = 4 ] && [ "$json" = 4 ]; then
    ok "server: four answers, all JSON"
else
    fail "server: $lines lines, $json JSON: $(printf '%s' "$answers" | head -c 300)"
fi
if printf '%s\n' "$answers" | tail -n 1 | grep -q '"answer":"4"'; then
    ok "server: answers after a refusal and a malformed request"
else
    fail "server: last answer $(printf '%s\n' "$answers" | tail -n 1 | head -c 200)"
fi

# every message a warning code is read from is still in Giac's sources: an
# update of Giac that rewords one fails here instead of losing the code
here=$(cd "$(dirname "$0")/.." && pwd)
giac="$here/vendor/giac/src/giac/cpp"
missing=""
rows=0
while IFS= read -r start; do
    rows=$((rows + 1))
    grep -qF -- "\"$start" "$giac"/*.cc || missing="$missing [$start]"
done < <(sed -n 's/^ *{"[a-z-]*", "\(.*\)"},$/\1/p' "$here/src/api/warnings.h")
if [ "$rows" -gt 0 ] && [ -z "$missing" ]; then
    ok "warning codes: all $rows messages are in Giac's sources"
else
    fail "warning codes: $rows rows; not in Giac's sources:$missing"
fi

# the shared library's exports
case "$system" in
    Linux*)  lib="$BUILD/libgiacflow.so"
             exports=$(nm -D --defined-only "$lib" | awk '{print $3}') ;;
    Darwin*) lib="$BUILD/libgiacflow.dylib"
             exports=$(nm -gU "$lib" | awk '{print $3}' | sed 's/^_//') ;;
    *)       lib="$BUILD/libgiacflow.dll"
             exports=$(objdump -p "$lib" | awk '/\[Ordinal\/Name Pointer\] Table/{t=1; next} t && /\]/{print $NF} t && /^$/{t=0}') ;;
esac
names=$(printf '%s\n' "$exports" | grep -v '^$' | sort | tr '\n' ' ')
if [ "$names" = "gf_call gf_close gf_free gf_interrupt gf_open gf_version " ]; then
    ok "shared library exports the six gf_* functions only"
else
    fail "shared library exports: $(printf '%s' "$names" | cut -c1-400)"
fi

echo "api: $passed passed, $failed failed"
exit "$failed"
