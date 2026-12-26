/* GT PSP EBOOT 0x0023f958 - leaf helper */
#include "gen_sg2_c6.h"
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

void gen_sg2_c6_0023f958(u32 value, GenObj_sg2_c6_arg1_9eba0d *object2, GenObj_sg2_c6_arg2_c2fde2 *object3)
{
  GenFrame_0023f958 frame;
  u32 result;
  void *handle;
  s32 *handle2;
  handle = GT_LOAD_P(void, object3->f_0_ptr1);
  if (handle == 0)
  {
    handle2 = GT_LOAD_P(void, object2->f_0);
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b98);
      handle = 0;
    }
    else
    {
      (void) handle;
    }
    GT_LOAD_FN(GenVfn_0023f958_1, GT_LOAD_P(GenVt_0023f958_object3, *(GT_PTR32(GenVt_0023f958_object3) *) handle2)->f_c)(&frame.f_38, handle2);
    gen_callee_b71f33_0023cc14(frame.f_3c, gen_arrs32_004f2ed8);
    gen_callee_7624e7_0023ef54(value, &frame.f_38, frame.f_3c);
    gen_callee_3403e7_002579ec(frame.f_3c);
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_40);
    }
  }
  else
  {
    result = gen_callee_ce996d_0023cad0();
    handle = gen_callee_2796d8_00272f20(handle, result);
    handle2 = GT_LOAD_P(void, object2->f_0);
    if (handle == 0)
    {
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f958_1, GT_LOAD_P(GenVt_0023f958_object3, *(GT_PTR32(GenVt_0023f958_object3) *) handle2)->f_c)(&frame.f_30, handle2);
      object3 = (void *) GT_LOAD_P(void, object3->f_0_ptr1);
      if (object3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f958_1, GT_LOAD_P(GenVt_0023f958_object3, object3->f_0)->f_c)(&frame.f_34, object3);
      gen_callee_e6ed9f_0023f6a0(value, &frame.f_30, &frame.f_34);
      if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_3e);
      }
      if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_3f);
      }
    }
    else
    {
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f958_1, GT_LOAD_P(GenVt_0023f958_object3, *(GT_PTR32(GenVt_0023f958_object3) *) handle2)->f_c)(frame.f_28, handle2);
      gen_callee_40ddb6_0023ce90(frame.f_2c, object3);
      gen_callee_7624e7_0023ef54(value, frame.f_28, frame.f_2c);
      gen_callee_3403e7_002579ec(frame.f_2c);
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), &frame.f_3d);
      }
    }
  }
  return;
}
