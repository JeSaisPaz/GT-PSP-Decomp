/* GT PSP EBOOT 0x0004d1e0 - leaf helper */
#include "gen_sg2_c1.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 fn_str_mcarparameter_0004d1e0(s32 *object, void *object2)
{
  GenFrame_0004d1e0 frame;
  u32 result;
  s32 offset;
  u8 *handle;
  s32 offset2;
  gen_callee_cc26a2_000507c4(&frame.f_3c, object2);
  if (frame.f_3c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  result = gen_callee_965f2e_00050678(frame.f_3c);
  gen_callee_5725f3_002579ec(&frame.f_3c);
  gen_callee_0aa8a6_000a1cc0(result, &frame.f_34, frame.f_30, frame.f_2c, frame.f_28, frame.f_24);
  gen_callee_0f94bd_00294c1c(&frame.f_38, 5);
  offset2 = 0;
  do
  {
    offset = GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004d1e0_1, frame.f_38)->f_14;
    gen_callee_3d8a37_00283eec(&frame.f_40, GenBitsF32(*((u32 *)(__INTPTR_TYPE__) (offset2 + ((s32)(__INTPTR_TYPE__) (&frame.f_34))))));
    handle = (u8 *)(__INTPTR_TYPE__) (offset + offset2);
    offset2 = offset2 + 4;
    if (((void *) handle) != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_40);
  }
  while (offset2 != 0x14);
  if (((void *) object) != (&frame.f_38))
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004d1e0_1, frame.f_38));
  }
  return gen_callee_3403e7_002579ec(&frame.f_38);
}
