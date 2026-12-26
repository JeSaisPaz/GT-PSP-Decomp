/* GT PSP EBOOT 0x00238544 - leaf helper */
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

u32 gen_sg2_b6_00238544(s32 *object, void *object2)
{
  GenFrame_00238544 frame;
  s32 state;
  u32 result;
  s32 offset;
  u32 *handle;
  s32 state2;
  void *handle2;
  GT_STORE_P(frame.f_40 , object);
  gen_callee_f12bff_002369d0(&frame.f_54, object2);
  if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00238544_1, frame.f_54) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
    handle2 = 0;
  }
  else
  {
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00238544_1, frame.f_54)->f_14_ptr);
  }
  gen_callee_3403e7_002579ec(&frame.f_54);
  state = gen_callee_4a85cc_002b8a48(handle2);
  gen_callee_0f94bd_00294c1c(frame.f_50, state);
  if (0 < state)
  {
    offset = 0;
    do
    {
      state2 = offset + 1;
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00238544_2, frame.f_50[0])->f_14_ptr) + (offset * 4);
      result = gen_callee_b429df_002b8a74(handle2, offset);
      gen_callee_d63559_00381eb8(&frame.f_5c, result, frame.f_5f);
      gen_callee_90caa8_002692d4(&frame.f_58, &frame.f_5c);
      if (handle != (&frame.f_58))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_58);
      }
      gen_callee_3403e7_002579ec(&frame.f_58);
      handle = (void *) (GT_LOAD_P(u8, frame.f_5c) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_5c) + (-4), 0xffffffff), offset < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_60);
      }
      offset = state2;
    }
    while (state != state2);
  }
  if (((void *) GT_LOAD_P(s32, frame.f_40)) != frame.f_50)
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_40), GT_LOAD_P(GenObj_sg2_b6_GenObjNest_00238544_2, frame.f_50[0]));
  }
  return gen_callee_3403e7_002579ec(frame.f_50);
}
