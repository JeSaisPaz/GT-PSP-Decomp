/* GT PSP EBOOT 0x00221428 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00221428(u32 value, s32 value2, u32 value3)
{
  GenFrame_00221428 frame;
  u32 result;
  (void) value;
  if (0 < value2)
  {
    gen_callee_ec58b1_00268410(frame.f_20, value3);
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fc4);
    }
    result = gen_callee_2aacc8_00267ffc(frame.f_20[0]);
    result = gen_callee_83ed11_003457a0(result);
    gen_callee_5725f3_002579ec(frame.f_20);
    gen_callee_b6df18_00345414(gen_arru8_0056550c, result);
  }
  return;
}
