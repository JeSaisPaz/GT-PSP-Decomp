/* GT PSP EBOOT 0x00062da4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00062da4(float value_float, GenObj_front_06_arg1_e38c5c *value2)
{
  u32 value = gt_fpu_bits(value_float);
  s32 state;
  if ((((u8) GT_LOAD_P(GenObj_front_06_GenObjNest_00062da4_1, value2->f_5ac)->f_5b6) != '\0') || ((state = gen_callee_8ab4e2_00062960(), state != 0)))
  {
    value = 0;
  }
  gen_callee_0e58c5_00062cd0(gt_fpu_from_bits(value), value2);
  return;
}
