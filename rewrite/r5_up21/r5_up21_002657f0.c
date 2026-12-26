/* GT PSP EBOOT 0x002657f0 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

float r5_up21_002657f0(GenObj_up21_arg0_8228db *source)
{
  u64 outcome;
  outcome = callee_b5068c_00373bf4(GT_LOAD_P(GenObj_up21_GenObjNest_002657f0_1, source->f_14)->f_4);
  return callee_0036dec8((s32) outcome, (s32) ((outcome) >> 0x20));
}
