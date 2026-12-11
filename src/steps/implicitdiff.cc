// implicitdiff(F, x, [y]) -- dy/dx of the curve F = 0 (or of an equation),
// from FlowCE's calculator Giac (kmisc.cc, under FLOWCE), which the step
// engine recognizes.  The desktop Giac registers it at start like its own.
//
// SPDX-License-Identifier: GPL-3.0-or-later
#include "flow_compat.h"

namespace giac {
  gen _implicitdiff(const gen & args,GIAC_CONTEXT){
    if ( args.type==_STRNG && args.subtype==-1) return  args;
    if (args.type!=_VECT || args._VECTptr->size()<2) return gensizeerr(contextptr);
    const vecteur & v=*args._VECTptr;
    const gen x=v[1],y=v.size()>2?v[2]:gen(identificateur("y"));
    if (x.type!=_IDNT || y.type!=_IDNT) return gensizeerr(contextptr);
    const gen F=v[0].is_symb_of_sommet(at_equal)?v[0]._SYMBptr->feuille[0]-v[0]._SYMBptr->feuille[1]:v[0];
    const gen r=normal(-derive(F,x,contextptr)/derive(F,y,contextptr),contextptr),n=_numer(r,contextptr),d=_denom(r,contextptr);
    // y*sin(x)/(cos(x)-8*y), not -y*sin(x)/(-cos(x)+8*y)
    return d.print(contextptr)[0]=='-'?symbolic(at_prod,makesequence(normal(-n,contextptr),symbolic(at_inv,normal(-d,contextptr)))):r;
  }
  static const char _implicitdiff_s []="implicitdiff";
  static define_unary_function_eval (__implicitdiff,&_implicitdiff,_implicitdiff_s);
  define_unary_function_ptr5( at_implicitdiff ,alias_at_implicitdiff,&__implicitdiff,0,true);
}
