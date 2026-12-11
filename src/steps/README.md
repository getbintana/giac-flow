# The step engine

From [FlowCE](https://github.com/tommyb3ll/FlowCE) by tommyb3ll (GPL-3.0),
commit `aa2c5cb44369265b7aceb727fbdf2ffb75d5c1cc` (2026-11-27), where it runs
on a calculator port of Giac (`tommyb3ll/ti-ce-giac` at `95bfe97`).  Here it
runs on the desktop Giac in `vendor/giac`.

| file | from FlowCE | what changed here |
|---|---|---|
| `steps.cc`, `steps.h`, `steps_text.h`, `steps_m3.inc`, `steps_m3c.inc`, `steps_series24.inc` | `src/` | four range inserts go through `flow_insert`; `steps.h` includes `flow_compat.h`; the evaluation helpers (`ev`, `degx`, `ratn`, `nrm`, `dnm`, `nmr`, `ab`, `evf`, `sub`, `evx`) turn the desktop Giac's exceptions into `undef` (`flow_undef_on_error`); `eq_factor` says "No real solution from this factor" only of a factor `realroot` finds no real root of, and refuses the chain otherwise (FlowCE said it of every factor of degree 2 or more: `x^3-2=0` and `x^5-x+1=0` have one) |
| `analyze.cc`, `analyze.h` | `src/` | two range inserts; the log pointer takes the desktop Giac's type; `analyze.h` includes `flow_compat.h` |
| `answer.cc`, `answer.h` | `src/` | one range insert; `flow_compat.h` in place of the calculator's `kdisplay.h` |

What the calculator Giac has and the desktop Giac lacks, kept out of the
copied files:

- `flow_compat.h` -- `flow_insert` (Giac's `imvector` has no range insert),
  `flow_undef_on_error`, `at_diff` as `at_derive` (as Giac's own `static.h`
  says), `_realroot` (from `csturm.h`, whose operators clash with the
  engine's), and the declarations below;
- `implicitdiff.cc` -- the `implicitdiff(F, x, [y])` command FlowCE adds to
  its Giac (`kmisc.cc`, under `FLOWCE`), registered with the parser at start;
- `khicas_compat.cc` -- `gen::is_plus()` and its siblings and the
  one-argument `symb_neg`, `symb_plus`, `symb_prod`, which the desktop Giac
  declares "for showsteps" but builds only for its calculator port; the
  sequences' names (`ti_seq_names`), the emulator's phase probe
  (`focus_phase`), and an empty `khicas_implicit_mult`: the calculator's
  TI-notation pre-pass is not ported, giac-flow reads Giac syntax;
- `xcas_compat.cc` -- `has_radical`, `merge_sqrt` and `ispnt`, from the
  calculator's display code (`kdisplay.cc`), which `answer.cc` uses;
  `vreverse` there is `std::reverse`.

The engine's own macros: `FLOWCE_STEPS`, `FLOWCE_SERIES` and
`FLOWCE_VECTORS` are defined; `HOSTGIAC` (FlowCE's host build) only adds
debug output and is not.
