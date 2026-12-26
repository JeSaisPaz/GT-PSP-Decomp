/* GT PSP EBOOT 0x000529cc - leaf helper */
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

u32 fn_str_mcarparameter_000529cc(s32 *object, void *object2)
{
  GenFrame_000529cc frame;
  void *handle;
  u32 *handle2;
  u8 *cursor;
  u8 *handle3;
  gen_callee_cc26a2_000507c4(&frame.f_38, object2);
  if (frame.f_38 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_38);
  gen_callee_bd973a_000a1a6c(handle, &frame.f_34, &frame.f_30);
  gen_callee_5725f3_002579ec(&frame.f_38);
  gen_callee_0f94bd_00294c1c(frame.f_2c, 2);
  handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_000529cc_1, frame.f_2c[0])->f_14);
  gen_callee_3d8a37_00283eec(&frame.f_3c, GenBitsF32(frame.f_34));
  if (handle2 != (&frame.f_3c))
  {
    gen_callee_a4acde_00257ad8(handle2, frame.f_3c);
  }
  gen_callee_3403e7_002579ec(&frame.f_3c);
  cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_000529cc_1, frame.f_2c[0])->f_14);
  gen_callee_be5e01_00281b1c(&frame.f_40, frame.f_30);
  handle3 = cursor + 4;
  if (((void *) handle3) != (&frame.f_40))
  {
    gen_callee_a4acde_00257ad8(handle3, frame.f_40);
  }
  gen_callee_3403e7_002579ec(&frame.f_40);
  if (((void *) object) != frame.f_2c)
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_000529cc_1, frame.f_2c[0]));
  }
  return gen_callee_3403e7_002579ec(frame.f_2c);
}
