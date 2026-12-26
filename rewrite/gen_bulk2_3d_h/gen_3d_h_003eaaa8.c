/* GT PSP EBOOT 0x003eaaa8 - leaf helper */
#include "gen_bulk2_3d_h.h"

u32 gen_3d_h_003eaaa8(GenVt_003eaaa8_value *value, u32 value2, u32 value3)
{
  GenFrame_003eaaa8 frame;
  gen_callee_00272aa0(frame.f_20);
  GT_LOAD_FN(GenVfn_003eaaa8_1, value->f_14)(frame.f_20, value2, 1, value3);
  return gen_callee_002579ec(frame.f_20);
}
