// flow_compat.h -- what FlowCE's calculator Giac has and the desktop Giac
// does not, for the step engine.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef FLOW_COMPAT_H
#define FLOW_COMPAT_H
#include <giacPCH.h>

// Giac's imvector has no range insert: v.insert(pos, first, last) reads as
// insert(pos, n, value) and is ambiguous.  This inserts one by one.
template <class V, class It>
inline void flow_insert(V &v, typename V::iterator pos, It first, It last)
{
    size_t at = pos - v.begin();
    for (; first != last; ++first, ++at)
        v.insert(v.begin() + at, *first);
}

// The calculator Giac is built without exceptions: an error is an undef
// value, and the engine is written for that (sub of a point where a power
// overflows is undef, and that check is skipped).  The desktop Giac throws;
// the engine's few entry points into Giac (ev, sub, ratn, ...) return undef
// instead.  An interruption also throws, after Giac raised `interrupted`,
// which the engine's loops test.
template <class F>
inline giac::gen flow_undef_on_error(F f)
{
    try {
        return f();
    } catch (std::runtime_error &) {
        return giac::undef;
    }
}

// The calculator Giac has its own at_diff; on the desktop "diff" is derive's
// name, and static.h says so for the static build only.
#ifndef at_diff
#define at_diff at_derive
#endif

namespace giac {
    // FlowCE adds implicitdiff(F, x, y) to its Giac (kmisc.cc); implicitdiff.cc
    // defines it here.
    extern const unary_function_ptr * const at_implicitdiff;
    // csturm.h's realroot; that header's operators clash with the engine's (giac-flow:
    // eq_factor asks whether a factor has a real root)
    gen _realroot(const gen & g, const context * contextptr);
}

namespace xcas {
    // xcas_compat.cc: KhiCAS's display helpers that answer.cc uses
    bool ispnt(const giac::gen & g);
    bool has_radical(const giac::gen & g);
    giac::gen merge_sqrt(const giac::gen & g, const giac::context * contextptr);
}
#endif
