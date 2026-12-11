#!/usr/bin/env bash
# The step corpus as a check: its parser and checker tests, the five
# corpora through build/giac-flow-steps, the line checker and the chain
# checker.  The counts are floors measured on giac-flow; a change that loses a
# chain or a proved line fails here, and one that gains raises the floor by
# hand.  corpus/known.txt holds the engine's known wrong chains: there the
# chain checker must find them, and everywhere else nothing.
#
#   tests/corpus.sh [build-dir]
#
# Needs python3; runs on Linux and macOS (the runner kills a stuck problem's
# process group, which Windows does not have).
#
# SPDX-License-Identifier: GPL-3.0-or-later
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=$(cd "${1:-$ROOT/build}" && pwd)
export STEPS_BIN="$BUILD/giac-flow-steps"
CORPUS="$ROOT/corpus"
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT

# the floors (2026-12-11, giac-flow over GeoGebra's Giac 1176b28)
PROBLEMS=195
WITH_STEPS=181
LINES_PROVED=785

passed=0
failed=0
ok() { echo "ok    $1"; passed=$((passed + 1)); }
fail() { echo "FAIL  $1"; failed=$((failed + 1)); }

if (cd "$CORPUS" && python3 -m unittest test_parse test_check test_chains) > "$OUT/unit.log" 2>&1; then
    ok "parser and checker tests: $(grep -E '^Ran ' "$OUT/unit.log")"
else
    fail "parser and checker tests: $(tail -n 5 "$OUT/unit.log" | tr '\n' ' ')"
fi

for c in core guide guide2 known units; do
    python3 "$CORPUS/steps.py" run "$CORPUS/corpus/$c.txt" --out "$OUT/$c" > "$OUT/run-$c.log" 2>&1 ||
        fail "run $c: $(tail -n 3 "$OUT/run-$c.log" | tr '\n' ' ')"
done
counts=$(python3 -I - "$OUT" <<'PY'
import json, sys
from pathlib import Path
rs = [json.loads(l) for p in sorted(Path(sys.argv[1]).glob("*/steps.jsonl"))
      for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]
ok = [r for r in rs if r["status"] == "ok" and r["ok"] and r["steps"]]
late = [r["expr"] for r in rs if r["status"] != "ok"]
print(len(rs), len(ok), len(late))
PY
)
read -r problems with_steps timeouts <<< "$counts"
if [ "$problems" = "$PROBLEMS" ] && [ "$timeouts" = 0 ]; then
    ok "$problems problems run, none stopped"
else
    fail "$problems problems run (expected $PROBLEMS), $timeouts stopped"
fi
if [ "$with_steps" -ge "$WITH_STEPS" ]; then
    ok "$with_steps problems with steps (floor $WITH_STEPS)"
else
    fail "$with_steps problems with steps, below the floor $WITH_STEPS"
fi

python3 "$CORPUS/check.py" "$OUT"/*/steps.jsonl > "$OUT/check.log" 2>&1
summary=$(grep -E '^pass [0-9]+' "$OUT/check.log" | tail -n 1)
proved=$(printf '%s' "$summary" | sed -E 's/^pass ([0-9]+).*/\1/')
if [ -n "$proved" ] && [ "$proved" -ge "$LINES_PROVED" ]; then
    ok "lines: $summary (floor $LINES_PROVED proved)"
else
    fail "lines: ${summary:-no summary} (floor $LINES_PROVED proved)"
fi

if python3 "$CORPUS/chains.py" "$OUT"/{core,guide,guide2,units}/steps.jsonl > "$OUT/chains.log" 2>&1; then
    ok "chains: $(tail -n 1 "$OUT/chains.log")"
else
    fail "chains: $(grep -vE '^$' "$OUT/chains.log" | head -n 8 | tr '\n' ' ' | cut -c1-600)"
fi

# the known wrong chain: the quintic's "no real solution" beside its real root
python3 "$CORPUS/chains.py" "$OUT/known/steps.jsonl" > "$OUT/known.log" 2>&1
if grep -qE '^claim-vs-answer +solve\(x\^5-x\+1=0,x\)' "$OUT/known.log" &&
   [ "$(tail -n 1 "$OUT/known.log")" = "1 chain problem(s)" ]; then
    ok "known wrong chains: the quintic's claim is caught"
else
    fail "known wrong chains: $(grep -vE '^$' "$OUT/known.log" | tr '\n' ' ' | cut -c1-600)"
fi

echo "corpus: $passed passed, $failed failed"
exit "$failed"
