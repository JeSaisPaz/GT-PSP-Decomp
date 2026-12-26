/* GT PSP EBOOT 0x0023dcb0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdomnode_0023dcb0(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_8e0260 *object4)
{
  GenFrame_0023dcb0 frame;
  s32 state;
  GenObj_save_23_0023dcb0_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_2e6928_0023ce90(&frame.f_40, gt_ptr_from_u32(value2));
    if (frame.f_40 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
      entry = GT_LOAD_P(GenObj_save_23_0023dcb0_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023dcb0_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b98);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0023dcb0_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0023dcb0_1, GT_LOAD_P(GenVt_0023dcb0_ptr, entry->f_0)->f_c)(&frame.f_44, entry);
    gen_callee_5006b1_0023cfb0(frame.f_3c, frame.f_40, &frame.f_44);
    if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), frame.f_4f);
    }
    gen_callee_5725f3_002579ec(&frame.f_40);
    if (frame.f_3c[0] == 0)
    {
      if ((1 < value3) && ((&object4->f_4) != object))
      {
        gen_callee_a4acde_00257ad8(object, object4->f_4);
      }
    }
    else
    {
      gen_callee_5dc774_00384f44(&frame.f_4c, frame.f_3c[0] + 0x44);
      gen_callee_90caa8_002692d4(&frame.f_48, &frame.f_4c);
      if (object != (&frame.f_48))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_48);
      }
      gen_callee_3403e7_002579ec(&frame.f_48);
      if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
      }
    }
    gen_callee_5725f3_002579ec(frame.f_3c);
  }
  return;
}
