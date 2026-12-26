/* GT PSP EBOOT 0x0027d5b8 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up51_0027d5b8(u32 *object, void *object2)
{
  GenFrame_0027d5b8 frame;
  gen_callee_73f0db_0027d0f4(&frame.f_20, object2);
  if (GT_LOAD_P(GenObj_up51_GenObjNest_0027d5b8_1, frame.f_20) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_004ad5fc);
  }
  gen_callee_7fbf53_00293a6c(frame.f_1c, GT_LOAD_P(GenObj_up51_GenObjNest_0027d5b8_1, frame.f_20)->f_28 == 0);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
