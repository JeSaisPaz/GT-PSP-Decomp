/* GT PSP EBOOT 0x00006e0c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mspectatordisplayface_00006e0c(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00006e0c frame;
  gen_callee_00006d24(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_front_GenObjNest_00006e0c_1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_00494334);
  }
  gen_callee_00006a94(GT_LOAD_P(GenObj_front_GenObjNest_00006e0c_1, frame.f_20[0])->f_e8);
  return gen_callee2_002579ec(frame.f_20);
}
