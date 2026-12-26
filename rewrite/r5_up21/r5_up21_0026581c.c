/* GT PSP EBOOT 0x0026581c - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u64 r5_up21_0026581c(GenObj_up21_arg0_a3eb1a *source)
{
  GenFrame_0026581c frame;
  frame.f_20[0] = 0;
  return gen_callee_3df643_fix3be203_0029b9cc(GT_LOAD_P(GenObj_up21_GenObjNest_0026581c_1, source->f_14)->f_4, frame.f_20);
}
