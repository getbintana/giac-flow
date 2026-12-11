// SPDX-License-Identifier: GPL-3.0-or-later
//
// The answer's warning codes: each is a fixed name for what Giac's log says
// when an answer rests on something it did not prove.  A line of the log is
// matched by its start; the first row that matches gives its code.  A line
// that starts "Warning" and matches no row is "other"; any other line (the
// progress Giac writes) is dropped.
//
// The list is the contract (include/giac-flow.h repeats it): a code is
// added, never renamed.  tests/api.sh checks that every start below is still
// in the Giac sources, so an update of Giac that rewords a message fails
// there instead of losing the code.  One row per line, as the check reads it.
#ifndef GIAC_FLOW_WARNINGS_H
#define GIAC_FLOW_WARNINGS_H

struct gf_warning_row {
    const char *code;
    const char *start;
};

static const gf_warning_row gf_warning_rows[] = {
    // a root of a polynomial with parameters was chosen at sample values
    {"root-choice", "Warning, choosing root of "},
    {"root-choice", "Warning, need to choose a branch for the root of a polynomial with parameters"},
    {"root-choice", "Unable to eval numerically, root choice may be wrong"},
    {"root-choice", "The choice was done assuming "},
    {"root-choice", "Bad branch, questionnable accuracy"},
    {"root-choice", "Warning: algsubs selected one branch"},
    {"root-sign", "Warning, checking for positivity of a root depending of parameters might return wrong sign"},
    // the antiderivative holds piece by piece
    {"constant-sign", "Warning, integration of abs or sign assumes constant sign by intervals"},
    {"discontinuity", "Discontinuities at zeroes of "},
    {"discontinuity", "Warning: piecewise indefinite integration does not return a continuous antiderivative"},
    // solutions not substituted back, or possibly missed
    {"unchecked-solutions", "Warning, solutions were not checked!"},
    {"unchecked-solutions", "Warning, solution does not seem to cancel "},
    {"unchecked-solutions", "Solution may be wrong since a and b are not prime together"},
    {"unchecked-solutions", "Warning! Solving parametric inequation requires assumption on parameters"},
    // the integer solutions of a periodic condition were not enumerated
    {"unchecked-solutions", "Warning: unable to find "},
    // a condition Giac assumed true
    {"assumption", "Warning, assuming "},
    {"assumption", "Warning: assuming integration and sum commutes"},
    {"assumption", "Assuming true condition "},
    {"assumption", "Assuming false condition "},
    {"assumption", "Simplification assuming "},
    {"assumption", "Making implicit assumption for sqrt argument "},
    {"assumption", "Auto-assuming "},
    {"assumption", "Periodic function. Auto assume"},
    {"assumption", "Inequation on periodic expression without assumptions on variable, adding assumption "},
    // an exact answer that went through floating point
    {"approximate", "Warning: floor value will use approx. evaluation"},
    {"approximate", "Warning converting to approx sqrt"},
    {"approximate", "Unable to find numeric integral using Romberg method"},
    {"approximate", "Unable to find exact eigenvalues. Trying approx"},
    {"approximate", "Error while checking exact value with approximate value, returning both!"},
    {"approximate", "Warning, ill-conditionned matrix"},
    {"approximate", "Warning, sign might return 0 incorrectly"},
    {"approximate", "Warning! Leaving "},
    {"approximate", "Warning: SVD for symbolic matrix may fail!"},
};

// Every code an answer may carry, in the order the header lists them.
static const char *const gf_warning_codes[] = {
    "root-choice", "root-sign", "constant-sign", "discontinuity",
    "unchecked-solutions", "assumption", "approximate", "other",
};

#endif
