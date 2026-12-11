// khicas_compat.cc -- definitions the desktop Giac declares for the step
// engine but builds only for its calculator port (KHICAS): gen.h has
// gen::is_plus() and its siblings "for showsteps", usual.h has the
// one-argument symb_neg.  Their bodies are those of the calculator Giac.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#include "flow_compat.h"

namespace giac {
  bool gen::is_plus() const { return type==_SYMB && _SYMBptr->sommet==at_plus; }
  bool gen::is_pow() const { return type==_SYMB && _SYMBptr->sommet==at_pow; }
  bool gen::is_neg() const { return type==_SYMB && _SYMBptr->sommet==at_neg; }
  bool gen::is_inv() const { return type==_SYMB && _SYMBptr->sommet==at_inv; }
  bool gen::is_prod() const { return type==_SYMB && _SYMBptr->sommet==at_prod; }
  gen symb_neg(const gen & args){ return symbolic(at_neg,args); }
  gen symb_plus(const gen & a){ return symbolic(at_plus,a); }
  gen symb_prod(const gen & g){ return symbolic(at_prod,g); }
}

// The sequences' one-letter names, set by the calculator's input pre-pass
// (tiinput_glue.cc); empty: steps.cc treats no letter as a sequence.
char ti_seq_names[4] = {0, 0, 0, 0};

extern "C" {
  // The calculator emulator's phase probe (focus.cc), which answer.cc writes.
  volatile unsigned char focus_phase = 0;

  // The calculator's TI-notation pre-pass (tiinput_glue.cc: 2sinx as
  // 2*sin(x)), called by answer_prepass only.  giac-flow reads Giac syntax:
  // nothing is rewritten.
  bool khicas_implicit_mult(char *, int) { return false; }
}
