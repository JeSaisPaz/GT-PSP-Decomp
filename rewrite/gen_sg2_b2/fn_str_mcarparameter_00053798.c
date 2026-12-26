/* GT PSP EBOOT 0x00053798 - leaf helper */
#include "gen_sg2_b2.h"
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

u32 fn_str_mcarparameter_00053798(s32 *object, void *object2)
{
  GenFrame_00053798 frame;
  void *handle;
  u32 result;
  u32 *handle2;
  u8 *cursor;
  u8 *handle3;
  u32 result2;
  gen_callee_cc26a2_000507c4(&frame.f_28, object2);
  if (frame.f_28 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_28);
  gen_callee_5725f3_002579ec(&frame.f_28);
  gen_callee_0f94bd_00294c1c(&frame.f_24, 2);
  handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00053798_1, frame.f_24)->f_14);
  result = gen_callee_e99266_000a20a8(handle);
  gen_callee_be5e01_00281b1c(&frame.f_2c, result);
  if (handle2 != (&frame.f_2c))
  {
    gen_callee_a4acde_00257ad8(handle2, frame.f_2c);
  }
  gen_callee_3403e7_002579ec(&frame.f_2c);
  cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00053798_1, frame.f_24)->f_14);
  result2 = gen_callee_e6169e_000a20c8(handle);
  handle3 = cursor + 4;
  gen_callee_be5e01_00281b1c(&frame.f_30, result2);
  if (((void *) handle3) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(handle3, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  if (((void *) object) != (&frame.f_24))
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00053798_1, frame.f_24));
  }
  return gen_callee_3403e7_002579ec(&frame.f_24);
}
