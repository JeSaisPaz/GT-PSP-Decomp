/* GT PSP EBOOT 0x0000b27c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracedisplayface_0000b27c(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0000b27c frame;
  gen_callee_0000b0c0(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_front_GenObjNest_0000b27c_1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004946f4);
  }
  GT_LOAD_P(GenObj_front_GenObjNest_0000b27c_2, GT_LOAD_P(GenObj_front_GenObjNest_0000b27c_1, frame.f_20[0])->f_e8)->f_8 = 0;
  return gen_callee2_002579ec(frame.f_20);
}
