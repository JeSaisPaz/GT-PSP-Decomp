/* GT PSP EBOOT 0x0021d3c0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mstreamplayer_0021d3c0(u32 *object, u32 value2, s32 value3, GenObj_save_21_arg3_76a068 *object4)
{
  GenFrame_0021d3c0 frame;
  u32 result;
  s32 state;
  GenObj_save_21_0021d3c0_ptr *entry;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021d3c0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a67ec);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021d3c0_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021d3c0_1, GT_LOAD_P(GenVt_0021d3c0_ptr, entry->f_0)->f_c)(&frame.f_24, entry);
    gen_callee_d395f6_0021ccc8(&frame.f_2c, value2);
    if (frame.f_2c == 0)
    {
      gen_callee_579d10_00257b7c(gen_str_004a67f4, GT_LOAD_P(u8, frame.f_24));
    }
    result = gen_callee_f9eb5d_0021caa4(gt_ptr_from_u32(frame.f_2c), GT_LOAD_P(u8, frame.f_24));
    gen_callee_7fbf53_00293a6c(&frame.f_28, result);
    if (object != (&frame.f_28))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_28);
    }
    gen_callee_3403e7_002579ec(&frame.f_28);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_30);
    }
  }
  return;
}
