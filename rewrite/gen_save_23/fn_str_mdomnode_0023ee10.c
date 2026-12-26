/* GT PSP EBOOT 0x0023ee10 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdomnode_0023ee10(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_0aec28 *object4)
{
  GenFrame_0023ee10 frame;
  s32 state;
  GenObj_save_23_0023ee10_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_2e6928_0023ce90(&frame.f_38, gt_ptr_from_u32(value2));
    if (frame.f_38 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
      entry = GT_LOAD_P(GenObj_save_23_0023ee10_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023ee10_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b98);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0023ee10_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0023ee10_1, GT_LOAD_P(GenVt_0023ee10_ptr, entry->f_0)->f_c)(&frame.f_3c, entry);
    gen_callee_42081a_0023e5e4(&frame.f_34, frame.f_38, &frame.f_3c, 0);
    gen_callee_90caa8_002692d4(frame.f_30, &frame.f_34);
    if (object != frame.f_30)
    {
      gen_callee_421647_00257ad8(object, frame.f_30[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_30);
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
    }
    gen_callee_5725f3_002579ec(&frame.f_38);
  }
  return;
}
