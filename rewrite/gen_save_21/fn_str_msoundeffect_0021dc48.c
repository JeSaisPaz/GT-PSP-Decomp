/* GT PSP EBOOT 0x0021dc48 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundeffect_0021dc48(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_d147aa *object4)
{
  GenFrame_0021dc48 frame;
  s32 state;
  GenObj_save_21_0021dc48_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 < 1)
  {
    return;
  }
  gen_callee_05c07e_0021d818(&frame.f_2c, gt_ptr_from_u32(value2));
  entry = GT_LOAD_P(GenObj_save_21_0021dc48_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a68b4);
    state = 0;
  }
  else
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021dc48_ptr, entry->f_0);
  }
  GT_LOAD_FN(GenVfn_0021dc48_1, GT_LOAD_P(GenVt_0021dc48_ptr, entry->f_0)->f_c)(frame.f_28, entry);
  if (value3 < 2)
  {
    if (frame.f_2c != 0)
      goto label_1;
    gen_callee_c7890d_00257b7c(gen_str_004a691c);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_save_21_0021dc48_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a68b4);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021dc48_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021dc48_2, GT_LOAD_P(GenVt_0021dc48_ptr, entry->f_0)->f_54)(entry);
  }
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a691c);
  }
  label_1:
  if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
  }

  gen_callee_5725f3_002579ec(&frame.f_2c);
  return;
}
