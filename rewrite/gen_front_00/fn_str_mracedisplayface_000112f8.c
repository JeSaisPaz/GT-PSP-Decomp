/* GT PSP EBOOT 0x000112f8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracedisplayface_000112f8(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_000112f8 frame;
  (void) value;
  (void) value2;
  gen_callee_0000b0c0(frame.f_20, gt_ptr_from_u32(value2));
  if (GT_LOAD_P(GenObj_front_GenObjNest_000112f8_1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004946f4);
  }
  gen_callee_0000f284(GT_LOAD_P(GenObj_front_GenObjNest_000112f8_1, frame.f_20[0])->f_e8, value3, value4);
  return gen_callee2_002579ec(frame.f_20);
}
