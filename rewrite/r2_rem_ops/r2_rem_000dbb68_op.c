/* GT PSP EBOOT 0x000dbb68 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000dbb68_op(GenObj_rem_arg0_86a118 *value, u32 value2, GenObj_rem_arg2_74e262 *value3, u32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  u8 result;
  s32 state;
  s32 state2;
  u32 result2;
  s32 word;
  GenObj_rem_000dbb68_ptr *entry;
  void *handle;
  u32 result3;
  s32 state3;
  s32 state4;
  (void) value2;
  (void) value4;
  handle = ((void *) value) + 4;
  gen_callee_20ba9c_000d0824(handle, gt_ptr_from_u32(value2));
  gen_callee_f2d029_000db790(value);
  gen_callee_c21ea0_000d1028(handle, ((void *) GT_LOAD_P(void, value->f_130)) + 0x5c);
  state = gen_callee_c633eb_000d0c9c(handle);
  if (state == 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000dbb68_ptr, value->f_148);
  }
  else
  {
    state2 = gen_callee_d12f2a_000d81f0(value);
    if (state2 == 0)
    {
      return 0;
    }
    state2 = gen_callee_323692_000e0ef8(GT_LOAD_P(void, value->f_640_ptr), handle, value3);
    entry = GT_LOAD_P(GenObj_rem_000dbb68_ptr, value->f_148);
    if (state2 == 0)
    {
      result3 = value->f_640_u32;
      result2 = GT_LOAD_FN(GenVfn_000dbb68_2, GT_LOAD_P(GenVt_000dbb68_ptr, entry->f_0)->f_70)(entry);
      gen_callee_6a8e89_000e09d0(result3, result2);
      value->f_640_u32 = 0;
      return 0;
    }
  }
  if (entry != 0)
  {
    result = value->f_640 != 0;
    if (result)
    {
      if ((value3 == 0) || ((state2 = value3->f_7c, state2 < 1)))
      {
        state2 = -1;
        (void) word;
      }
      else
      {
        (void) word;
      }
      result2 = GT_LOAD_FN(GenVfn_000dbb68_2, GT_LOAD_P(GenVt_000dbb68_ptr, entry->f_0)->f_10)(entry);
      gen_callee_cc97fe_000e03d0(GT_LOAD_P(void, value->f_640_ptr), result2, state2);
      entry = GT_LOAD_P(GenObj_rem_000dbb68_ptr, value->f_148);
      state2 = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000dbb68_ptr, entry->f_0);
    }
    else
    {
      state2 = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000dbb68_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_000dbb68_1, GT_LOAD_P(GenVt_000dbb68_ptr, entry->f_0)->f_c)(entry, result);
    GT_LOAD_FN(GenVfn_000dbb68_1, GT_LOAD_P(GenVt_000dbb68_obj1, ((GenObj_rem_000dbb68_obj1 *) GT_LOAD_P(GenObj_rem_000dbb68_ptr, value->f_148))->f_0)->f_80)(GT_LOAD_P(GenObj_rem_000dbb68_ptr, value->f_148), value->f_640 != 0);
  }
  if (state == 0)
  {
    value->f_5b5 = 1;
  }
  else
  {
    value->f_5b5 = 0;
  }
  gen_callee_8d049d_000d8784(value, 1);
  gen_callee_55ddcb_000d376c(value, 1);
  result2 = gen_callee_cf94ad_000d0c6c(handle);
  gen_callee_d267ee_000f9974(result2);
  state3 = gen_callee_da2b45_000d22fc(handle);
  if (state3 == 2)
  {
    value->f_628 = value->f_62c;
    gen_callee_a2bcb5_000caf14(GT_LOAD_P(void, value->f_62c_ptr), value, handle, value->f_134, value->f_14);
    gen_callee_06ee01_000caf38(value->f_628, 0);
    result2 = gen_callee_74adb5_000d0c50(handle);
    gen_callee_a09abd_000caf58(gt_ptr_from_u32(value->f_628), result2);
  }
  state4 = gen_callee_da2b45_000d22fc(handle);
  if (state4 == 4)
  {
    value->f_630 = value->f_634;
    gen_callee_ff8193_000e3790(GT_LOAD_P(void, value->f_634_ptr), value, handle, value->f_134, value->f_14);
    gen_callee_c41926_000e37a4(value->f_630, 0);
  }
  result2 = gen_callee_97c7be_000d832c(value, value5, 1);
  return result2;
}
