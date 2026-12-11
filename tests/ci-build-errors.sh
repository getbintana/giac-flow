#!/usr/bin/env bash
# A failed build's distinct compiler and linker errors as one GitHub
# annotation, and the log's tail for whoever can read it.
#
#   tests/ci-build-errors.sh <system> <build.log>
#
# SPDX-License-Identifier: GPL-3.0-or-later
system=$1
log=$2
errors=$(tr -d '\r' < "$log" | grep -E 'error:|undefined reference|Undefined symbols|ld: ' \
         | sed -E 's|^.*/vendor/giac/src/giac/||; s|^.*/src/steps/||; s|^.*/tools/||' \
         | sort -u | head -15 | tr '\n' ' ' | cut -c1-3500)
echo "::error title=$system build::${errors:-no compiler error in the log; see its tail}"
tail -n 60 "$log"
