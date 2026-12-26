/* GT PSP EBOOT 0x003f1c1c - leaf helper */
#include "gen_bulk2_3d_j.h"

void gen_3d_j_003f1c1c(GenObj_3d_j_arg0_5f5451 *value, GenObj_3d_j_arg1_d4ae63 *value2)
{
  u32 result;
  s32 state;
  result = gen_callee_00161b18();
  state = gen_callee_00272f20(value2, result);
  if ((state == 0) || ((value2->f_e0 & 0x40000) == 0))
  {
    return;
  }
  gen_callee_0019efcc(value->f_4, value2);
  return;
}
