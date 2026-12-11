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

A spike.  What builds today:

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
`bintana-giac` runs against it unchanged.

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

The plan: a C++ core over Giac, a stable C API (JSON in, JSON out), the step
engine, a curated set of commands (Giac reads files: `read("…")` works), and
a small executable on top of the library for callers that need a process of
their own (a hard timeout, a crash that does not take the caller with it).

## License

GPL-3.0-or-later, as Giac and FlowCE are.
