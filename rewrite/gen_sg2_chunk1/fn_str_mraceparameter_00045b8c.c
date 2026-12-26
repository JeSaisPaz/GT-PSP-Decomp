/* GT PSP EBOOT 0x00045b8c - leaf helper */
#include "gen_sg2_chunk1.h"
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

void fn_str_mraceparameter_00045b8c(u32 *object, u32 value2, s32 value3, GenObj_sg2_chunk1_arg3_ab06d6 *object4)
{
  GenFrame_00045b8c frame;
  void *handle;
  u32 result;
  void *handle2;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_0a67fe_00043008(object, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    handle = gen_callee_e5e140_00042e50(frame.f_38);
    gen_callee_5725f3_002579ec(&frame.f_38);
    gen_callee_d10203_000d1e80(handle);
    gen_callee_e90c9d_00259ee8(&frame.f_3c);
    if (object != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
  }
  else
  {
    gen_callee_0a67fe_00043008(object, value2);
    if (frame.f_34 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    handle = gen_callee_e5e140_00042e50(frame.f_34);
    gen_callee_5725f3_002579ec(&frame.f_34);
    handle2 = (void *) GT_LOAD_P(GenVt_00045b8c_object4, object4->f_0);
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
    }
    result = gen_callee_91e219_00267f34();
    handle2 = gen_callee_2796d8_00272f20(handle2, result);
    object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
    if (handle2 == 0)
    {
      if (object4 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498b80);
        handle2 = 0;
      }
      else
      {
        handle2 = (void *) GT_LOAD_P(GenVt_00045b8c_object4, object4->f_0);
      }
      GT_LOAD_FN(GenVfn_00045b8c_1, GT_LOAD_P(GenVt_00045b8c_object4, object4->f_0)->f_50)(object4);
      gen_callee_54fbe3_000d1ed0(handle);
    }
    else
    {
      if (object4 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498b80);
        handle2 = 0;
      }
      else
      {
        handle2 = (void *) GT_LOAD_P(GenVt_00045b8c_object4, object4->f_0);
      }
      GT_LOAD_FN(GenVfn_00045b8c_2, GT_LOAD_P(GenVt_00045b8c_object4, object4->f_0)->f_c)(frame.f_30, object4);
      gen_callee_74a38f_000d1fa4(handle, GT_LOAD_P(u8, frame.f_30[0]));
      if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_40);
      }
    }
  }
  return;
}
