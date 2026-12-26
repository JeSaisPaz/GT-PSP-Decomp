/* GT PSP EBOOT 0x0021c8cc - leaf helper */
#include "gen_save_21.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021c8cc(float value_float, float value2_float, GenObj_save_21_arg2_f2fffd *value3, u32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  GenObj_save_21_0021c8cc_ptr *entry;
  s32 state;
  s32 state2;
  state = value3->f_18;
  entry = GT_LOAD_P(GenObj_save_21_0021c8cc_ptr, value3->f_14);
  if (state == 0)
  {
    if (entry == 0)
    {
      return (u8) (0);
    }
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021c8cc_ptr, entry->f_0);
  }
  else
  {
    GT_LOAD_FN(GenVfn_0021c8cc_1, GT_LOAD_P(GenVt_0021c8cc_ptr, entry->f_0)->f_34)(0.0f, entry, state, gt_ptr_from_u32(value5), value2_float);
    GT_LOAD_FN(GenVfn_0021c8cc_2, GT_LOAD_P(GenVt_0021c8cc_ptr, entry->f_0)->f_38)(entry, state);
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021c8cc_ptr, entry->f_0);
  }
  state2 = GT_LOAD_FN(GenVfn_0021c8cc_3, GT_LOAD_P(GenVt_0021c8cc_ptr, entry->f_0)->f_2c)(gt_fpu_from_bits(value), gt_fpu_from_bits(value2), gt_fpu_from_bits(value3->f_1c), entry, value4, value5, 0);
  value3->f_18 = state2;
  return (u8) (state2 != 0);
}
