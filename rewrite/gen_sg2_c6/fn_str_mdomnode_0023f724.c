/* GT PSP EBOOT 0x0023f724 - leaf helper */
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

void fn_str_mdomnode_0023f724(u32 value, u32 value2, s32 value3, GenObj_sg2_c6_arg3_0da2d7 *object4)
{
  GenFrame_0023f724 frame;
  u32 result;
  void *handle;
  GenObj_sg2_c6_0023f724_ptr *entry;
  s32 *handle2;
  (void) value;
  if (1 < value3)
  {
    handle = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_4);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b98);
    }
    result = gen_callee_ce996d_0023cad0();
    handle = gen_callee_2796d8_00272f20(handle, result);
    handle2 = &frame.f_34;
    if (handle == 0)
    {
      gen_callee_3fccac_0023ce90(handle2, value2);
      if (frame.f_34 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_0);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_0);
      }
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f724_1, GT_LOAD_P(GenVt_0023f724_ptr, entry->f_0)->f_c)(&frame.f_38, entry);
      entry = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f724_1, GT_LOAD_P(GenVt_0023f724_ptr, entry->f_0)->f_c)(&frame.f_3c, entry);
      gen_callee_e6ed9f_0023f6a0(frame.f_34, &frame.f_38, &frame.f_3c);
      if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_3f);
      }
      if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_40);
      }
    }
    else
    {
      handle2 = frame.f_28;
      gen_callee_3fccac_0023ce90(handle2, value2);
      if (frame.f_28[0] == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_0);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f724_ptr, object4->f_0);
      }
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f724_1, GT_LOAD_P(GenVt_0023f724_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
      gen_callee_40ddb6_0023ce90(frame.f_30, &object4->f_4);
      gen_callee_7624e7_0023ef54(frame.f_28[0], &frame.f_2c, frame.f_30);
      gen_callee_3403e7_002579ec(frame.f_30);
      if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_3e);
      }
    }
    gen_callee_5725f3_002579ec(handle2);
  }
  return;
}
