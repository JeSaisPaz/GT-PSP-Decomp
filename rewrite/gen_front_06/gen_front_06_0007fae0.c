/* GT PSP EBOOT 0x0007fae0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007fae0(u32 value, s32 value2)
{
  u32 result;
  s32 state;
  gen_callee_69ff45_0034a648(gt_ptr_from_u32(value));
  if (value2 == 0)
  {
    return;
  }
  gen_callee_ff4e7a_0006b8cc(value2);
  gen_callee_bf7d62_0006b8e4(value2);
  result = gen_callee_f7e3a4_0006b8dc(value2);
  state = gen_callee_f84c27_0006b8c4(value2, result);
  if (state == 3)
  {
    gen_callee_55fccd_0007f29c(value, value2);
    return;
  }
  gen_callee_6d15ea_0007e030(value, value, value2);
  return;
}
