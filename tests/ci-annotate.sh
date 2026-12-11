#!/usr/bin/env bash
# A test script's log (smoke.sh, api.sh) as GitHub annotations: one error per
# failed check and a notice with the summary.  Exits non-zero when a check
# failed or the script did not finish.
#
#   tests/ci-annotate.sh <system> <log>
#
# SPDX-License-Identifier: GPL-3.0-or-later
set -u
system=$1
log=$2
summary=$(tr -d '\r' < "$log" | grep -E '^[a-z]+: [0-9]+ passed' | tail -n 1)
name=${summary%%:*}
name=${name:-$(basename "$log" .log)}
tr -d '\r' < "$log" | grep '^FAIL' | while IFS= read -r line; do
    echo "::error title=$system $name::$(printf '%s' "$line" | cut -c1-900)"
done
echo "::notice title=$system $name::${summary:-no summary: the test did not finish}"
case "$summary" in
    *", 0 failed") exit 0 ;;
    *) exit 1 ;;
esac
