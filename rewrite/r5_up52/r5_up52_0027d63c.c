/* GT PSP EBOOT 0x0027d63c - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up52_0027d63c(u8 *source_object, u32 source, s32 input)
{
  GenFrame_0027d63c frame;
  (void) source;
  if (input == 0)
  {
    callee_0027d0f4(frame.f_1c, gt_ptr_from_u32(source));
    if (GT_LOAD_P(GenObj_up52_GenObjNest_0027d63c_1, frame.f_1c[0]) == 0)
    {
      callee_00257b7c(gen_arru8_004ad5fc);
    }
    callee_00281b1c(&frame.f_20, GT_LOAD_P(GenObj_up52_GenObjNest_0027d63c_1, frame.f_1c[0])->f_28);
    if (((void *) source_object) != (&frame.f_20))
    {
      callee_a4acde_00257ad8(source_object, frame.f_20);
    }
    callee_3403e7_002579ec(&frame.f_20);
    callee_3403e7_002579ec(frame.f_1c);
  }
  return;
}
