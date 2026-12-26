/* GT PSP EBOOT 0x0000b1a8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracedisplayface_0000b1a8(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0000b1a8 frame;
  gen_callee_0000b0c0(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_front_GenObjNest_0000b1a8_1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004946f4);
  }
  gen_callee_00009e40(GT_LOAD_P(GenObj_front_GenObjNest_0000b1a8_1, frame.f_20[0])->f_e8);
  return gen_callee2_002579ec(frame.f_20);
}
