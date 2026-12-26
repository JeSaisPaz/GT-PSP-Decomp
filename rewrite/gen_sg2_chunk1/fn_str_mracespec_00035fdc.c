/* GT PSP EBOOT 0x00035fdc - leaf helper */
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

void fn_str_mracespec_00035fdc(u32 *object, u32 value2, s32 value3, GenObj_sg2_chunk1_arg3_920773 *object4)
{
  GenFrame_00035fdc frame;
  u32 result;
  u64 code;
  void *handle;
  if (0 < value3)
  {
    handle = (void *) GT_LOAD_P(GenVt_00035fdc_object4, object4->f_0);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00497b94);
    }
    result = gen_callee_91e219_00267f34();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle == 0)
    {
      gen_callee_6e94a0_00034fbc(&frame.f_34, value2);
      if (frame.f_34 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00497bf8);
        object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
      }
      else
      {
        object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
      }
      if (object4 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00497b94);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_00035fdc_object4, object4->f_0);
      }
      code = GT_LOAD_FN(GenVfn_00035fdc_1, GT_LOAD_P(GenVt_00035fdc_object4, object4->f_0)->f_50)(object4);
      result = (u32) gen_callee_7372e6_00034e68(frame.f_34, 0, (u32) code, (u32) (code >> 32));
      gen_callee_5725f3_002579ec(&frame.f_34);
    }
    else
    {
      object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
      if (object4 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00497b94);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_00035fdc_object4, object4->f_0);
      }
      GT_LOAD_FN(GenVfn_00035fdc_2, GT_LOAD_P(GenVt_00035fdc_object4, object4->f_0)->f_c)(frame.f_30, object4);
      gen_callee_6e94a0_00034fbc(&frame.f_38, value2);
      if (frame.f_38 == 0)
      {
        gen_callee_579d10_00257b7c(gen_str_00497bf8, GT_LOAD_P(u8, frame.f_30[0]));
      }
      result = (u32) gen_callee_71a723_00034e28(frame.f_38, GT_LOAD_P(u8, frame.f_30[0]));
      gen_callee_5725f3_002579ec(&frame.f_38);
      if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_40);
      }
    }
    gen_callee_be5e01_00281b1c(&frame.f_3c, result);
    if (object != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
  }
  return;
}
