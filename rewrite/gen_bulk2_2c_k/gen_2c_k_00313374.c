/* GT PSP EBOOT 0x00313374 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00313374(GenObj_2c_k_arg0_f21b92 *value)
{
  s32 offset;
  value->f_19f4 = value->f_1c - value->f_14;
  gen_callee_00324c74(((void *) value) + 0x19b0);
  gen_callee_00324c44(((void *) value) + 0x1984);
  offset = value->f_19ec;
  value->f_14 = offset;
  value->f_1c = offset + value->f_19f0;
  value->f_18 = offset;
  if (value->f_19f0 == 0)
  {
    GT_LOAD_P(GenObj_2c_k_GenObjNest_00313374_1, value->f_19e0)->f_15 = 1;
    gen_callee_0037734c(((void *) value) + 0x1878, 1);
  }
  return;
}
