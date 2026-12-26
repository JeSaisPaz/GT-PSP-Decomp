/* GT PSP EBOOT 0x0001cc0c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001cc0c(u32 value, s32 value2, s32 value3)
{
  GenFrame_0001cc0c frame;
  u32 result;
  (void) value;
  if (1 < value2)
  {
    gen_callee_001a7370(&frame.f_20, value3);
    gen_callee_0001ca54(frame.f_20);
    gen_callee_00165244(frame.f_1c, value3 + 4);
    gen_callee_0001cb68(frame.f_1c[0]);
    result = gen_callee_0030579c();
    gen_callee_00306bc0(result, gt_u32_from_ptr((const void *)gen_func_0001cdf8), 0);
    gen_callee2_002579ec(frame.f_1c);
    gen_callee2_002579ec(&frame.f_20);
  }
  return;
}
