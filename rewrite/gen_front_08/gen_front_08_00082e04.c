/* GT PSP EBOOT 0x00082e04 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00082e04(GenObj_front_08_arg0_0bf8f9 *value, u32 value2)
{
  if ((value->f_40 == 0) || ((GT_LOAD_P(GenObj_front_08_GenObjNest_00082e04_1, value->f_68)->f_26 & 1) != 0))
  {
    return;
  }
  gen_callee_96cfb6_000818b0(value);
  gen_callee_d68c02_00080b98(value);
  gen_callee_666246_00082b00(value, value2, GT_LOAD_P(s8, value->f_184));
  return;
}
