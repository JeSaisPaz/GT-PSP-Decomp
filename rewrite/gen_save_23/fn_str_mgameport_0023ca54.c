/* GT PSP EBOOT 0x0023ca54 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgameport_0023ca54(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0023ca54 frame;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_cc64b2_0023b76c(&frame.f_20, gt_ptr_from_u32(value2));
    gen_callee_ec58b1_00268410(frame.f_1c, value4);
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9a50);
    }
    gen_callee_af60fe_0023c94c(frame.f_20, frame.f_1c);
    gen_callee_3403e7_002579ec(frame.f_1c);
    gen_callee_5725f3_002579ec(&frame.f_20);
  }
  return;
}
