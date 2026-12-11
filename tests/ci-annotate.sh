#!/usr/bin/env bash
# The smoke test's log as GitHub annotations: one error per failed check and
# a notice with the summary.  Exits non-zero when a check failed.
#
#   tests/ci-annotate.sh <system> <smoke.log>
#
# SPDX-License-Identifier: GPL-3.0-or-later
set -u
system=$1
log=$2
tr -d '\r' < "$log" | grep '^FAIL' | while IFS= read -r line; do
    echo "::error title=$system smoke::$(printf '%s' "$line" | cut -c1-900)"
done
summary=$(tr -d '\r' < "$log" | grep '^smoke:' | tail -n 1)
echo "::notice title=$system smoke::${summary:-no summary: the test did not finish}"
case "$summary" in
    *", 0 failed") exit 0 ;;
    *) exit 1 ;;
esac
