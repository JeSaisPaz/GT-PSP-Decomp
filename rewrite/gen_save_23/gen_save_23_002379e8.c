/* GT PSP EBOOT 0x002379e8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002379e8(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_9e8e57 *object4)
{
  GenFrame_002379e8 frame;
  s32 state;
  GenObj_save_23_002379e8_ptr *entry;
  u32 result;
  (void) value;
  if (0 < value3)
  {
    result = 0x40400000;
    if (value3 < 2)
    {
      entry = GT_LOAD_P(GenObj_save_23_002379e8_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_002379e8_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9518);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002379e8_ptr, entry->f_0);
      }
      result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002379e8_1_f, GT_LOAD_P(GenVt_002379e8_ptr, entry->f_0)->f_54)(entry));
      entry = GT_LOAD_P(GenObj_save_23_002379e8_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002379e8_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_002379e8_2, GT_LOAD_P(GenVt_002379e8_ptr, entry->f_0)->f_c)(frame.f_28, entry);
    gen_callee_f3d7f4_002369d0(&frame.f_2c, value2);
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    gen_callee_96f68a_002363e4(gt_ptr_from_u32((u32) frame.f_2c), GT_LOAD_P(u8, frame.f_28[0]), gt_fpu_from_bits(result));
    gen_callee_5725f3_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
    }
  }
  return;
}
