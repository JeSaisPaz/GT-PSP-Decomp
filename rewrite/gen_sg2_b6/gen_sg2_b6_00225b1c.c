/* GT PSP EBOOT 0x00225b1c - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 gen_sg2_b6_00225b1c(s32 *object)
{
  GenFrame_00225b1c frame;
  u32 result;
  u32 *handle;
  u8 *cursor;
  u8 *handle2;
  result = gen_callee_85fa6a_002b583c();
  gen_callee_0f94bd_00294c1c(frame.f_28, 2);
  handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00225b1c_1, frame.f_28[0])->f_14);
  gen_callee_be5e01_00281b1c(&frame.f_2c, result & 0x3ff);
  if (handle != (&frame.f_2c))
  {
    gen_callee_a4acde_00257ad8(handle, frame.f_2c);
  }
  gen_callee_3403e7_002579ec(&frame.f_2c);
  cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00225b1c_1, frame.f_28[0])->f_14);
  gen_callee_be5e01_00281b1c(&frame.f_30, (result & 0xffff) >> 10);
  handle2 = cursor + 4;
  if (((void *) handle2) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(handle2, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  if (((void *) object) != frame.f_28)
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00225b1c_1, frame.f_28[0]));
  }
  return gen_callee_3403e7_002579ec(frame.f_28);
}
