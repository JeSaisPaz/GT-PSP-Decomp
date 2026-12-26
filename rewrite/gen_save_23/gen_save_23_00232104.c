/* GT PSP EBOOT 0x00232104 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00232104(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_15b923 *object4)
{
  GenFrame_00232104 frame;
  s32 state;
  GenObj_save_23_00232104_ptr *entry;
  (void) value;
  if (1 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_00232104_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00232104_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00232104_1, GT_LOAD_P(GenVt_00232104_ptr, entry->f_0)->f_c)(&frame.f_18, entry);
    entry = GT_LOAD_P(GenObj_save_23_00232104_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00232104_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00232104_1, GT_LOAD_P(GenVt_00232104_ptr, entry->f_0)->f_c)(&frame.f_14, entry);
    gen_callee_1fdf6a_002314ec(&frame.f_1c, value2);
    if (frame.f_1c == 0)
    {
      gen_callee_579d10_00257b7c(gen_str_004a8f04, GT_LOAD_P(u8, frame.f_18));
    }
    gen_callee_215dcd_002311b4(frame.f_1c, GT_LOAD_P(u8, frame.f_18), GT_LOAD_P(u8, frame.f_14));
    gen_callee_5725f3_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), frame.f_1f);
    }
    if (((GT_LOAD_P(u8, frame.f_18) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18) + (-0xc), &frame.f_20);
    }
  }
  return;
}
