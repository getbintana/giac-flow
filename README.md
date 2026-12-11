# giac-flow

A computer algebra library with textbook steps, built on Giac, meant to be
reused by other programs and to build on Linux, Windows and macOS from the
start.

**An independent project.**  It is not part of Giac, nor of FlowCE, and is
not endorsed by their authors:

- **Giac** is the computer algebra system of Bernard Parisse and Renée De
  Graeve (Institut Fourier, Université Grenoble Alpes).  `vendor/giac` is
  [GeoGebra's mirror](https://github.com/geogebra/giac) of it, unmodified, at
  a pinned commit; its only prerequisites are GMP and MPFR.
- The step engine comes from **[FlowCE](https://github.com/tommyb3ll/FlowCE)**
  by tommyb3ll, written for the TI-84 Plus CE on a calculator port of Giac;
  here it is ported to the desktop Giac.

## Status

Early.  What builds today:

```sh
git submodule update --init
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build -j
build/giac-eval "factor(x^12-1)" "evalf(200/3,30)"
```

`giac-core` is Giac as a static library; `giac-eval` evaluates its
arguments, one line each, with the time each took.  `giac-flow` is the step
engine (`src/steps`, see its README) and `giac-steps -S -e EXPR` prints a
problem's steps in the format of FlowCE's host driver, so the step corpus of
`bintana-giac-flow` runs against it unchanged.

Measured on that corpus (195 problems), against FlowCE's calculator build:

| | |
|---|---:|
| the same chain | 71 |
| the same rules, the math differing only in spacing, `√` or parentheses | 99 |
| the same rules, the math differing in a term's order or a simplification | 7 |
| a different chain (an extra closing line, a step order) | 5 |
| no steps in either | 9 |
| steps lost (two `grad`, which the calculator reads as `diff(f,[x,y])`; one one-sided limit) | 3 |
| steps gained | 1 |

Every displayed identity checked with the calculator's Giac as the oracle:
779 pass, 96 unproved, **0 wrong** (the calculator build: 785, 96, 0); chain
checks: **0 problems** (the calculator build: 2, a "no real solution" claim
beside the real root of x^5-x+1).

## The C API

`include/giac-flow.h`: a session and one call that takes a JSON request
and answers JSON, so a new field never changes a signature.

```c
gf_session *s = gf_open(NULL);           /* {"digits":12,"timeout_ms":20000} */
char *r = gf_call(s, "{\"op\":\"steps\",\"expr\":\"integrate(x*sin(x),x)\"}");
/* {"ok":true,"answer":"-x*cos(x)+sin(x)","steps":[{"title":"Integration by parts",
    "formula":"...","math":"...","depth":0},...],"methods":0,"method":"",
    "error":"","timeout":false,"ms":3.1} */
gf_free(r);
gf_close(s);
```

| op | fields | answer |
|---|---|---|
| `eval` | `expr`, `digits` (an approximation) | `answer`, `latex` |
| `steps` | `expr`, `method` (a problem's other way) | `answer`, `steps`, `methods`, `method` |
| `analyze` | `expr` | `lines` (`kind`, `sep`, `text`, `math`) |
| `version` | | `version` |

Every answer has `ok`, `error`, `timeout` and `ms`, and a failed call
answers its op's fields too, empty.  `timeout_ms` in any request overrides
the session's budget, and `gf_interrupt` stops a call from another thread.

`expr` is Giac syntax, read with two changes, both for a textbook's sake:
a decimal literal is the exact fraction it names (`0.5` is `1/2`, `9.81` is
`981/100`; `"exact": false` keeps it a decimal), and square roots in
answers are written `sqrt(...)`, as Giac reads them back, where GeoGebra's
Giac prints `√`.  A stopped call leaves the session usable: it starts
again from a fresh Giac context.

**Only mathematics.**  An expression is parsed, then every function it names
must be on the library's list (`src/api/giac-flow.cc`) or the request is
refused before anything runs: Giac's file and system commands (`read`,
`write`, `system`), what parses a string at run time (`expr`, `eval`) and
assignment are not on it.  Giac's progress messages do not reach stdout.

Calls are serialized across the process (Giac's interruption flags and the
step engine's state are global); each session has its own Giac context.

Three ways to use it:

- `giac-flow` -- the static library;
- `libgiacflow` (`.so`, `.dylib`, `.dll`) -- the same API as a shared
  library that exports the six `gf_*` functions and nothing else;
- `giac-flow-server` -- the library in a process of its own: one JSON request
  per line on stdin, one answer per line on stdout.  A caller that needs a
  hard deadline, or must outlive a crash in Giac, runs it and kills it.

`tests/api.sh` runs the API's tests (`tests/api_test.cc`), checks the server
and the shared library's exports; CI runs it on Linux, macOS and Windows
with `tests/smoke.sh`.

## License

GPL-3.0-or-later, as Giac and FlowCE are.
