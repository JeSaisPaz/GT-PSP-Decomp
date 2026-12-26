/* GT PSP EBOOT 0x000072d8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mspectatordisplayface_000072d8(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_000072d8 frame;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_00006d24(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front_GenObjNest_000072d8_1, frame.f_20[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_00494334);
    }
    gen_callee_00007184(GT_LOAD_P(GenObj_front_GenObjNest_000072d8_1, frame.f_20[0])->f_e8, value3, value4);
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
