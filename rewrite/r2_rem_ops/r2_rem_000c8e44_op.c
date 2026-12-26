/* GT PSP EBOOT 0x000c8e44 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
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

void r2_rem_000c8e44_op(GenObj_rem_arg0_448449 *value, GenObj_rem_arg1_1d3691 *object2, void *value3, s32 value4, void *value5, GenObj_rem_arg5_2c41d6 *object6)
{
  u8 word;
  GenObj_rem_000c8e44_tmp *entry;
  GenObj_rem_000c8e44_ptr *entry2;
  s32 word2;
  s32 prev_val4;
  void *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  u64 result;
  if (GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c) != 0)
  {
    fvalue3 = (float) GT_LOAD_FN(GenVfn_000c8e44_1, GT_LOAD_P(GenVt_000c8e44_obj1, ((GenObj_rem_000c8e44_obj1 *) GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c))->f_0)->f_14)(((GenObj_rem_000c8e44_obj1 *) GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c)));
    fvalue6 = GenMulF(fvalue3, 0.5f);
    entry = (void *) GT_LOAD_FN(GenVfn_000c8e44_2, GT_LOAD_P(GenVt_000c8e44_obj1, ((GenObj_rem_000c8e44_obj1 *) GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c))->f_0)->f_18)(GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c), value4);
    if (entry == 0)
    {
      entry = (void *) GT_LOAD_FN(GenVfn_000c8e44_2, GT_LOAD_P(GenVt_000c8e44_obj1, ((GenObj_rem_000c8e44_obj1 *) GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c))->f_0)->f_18)(GT_LOAD_P(GenObj_rem_000c8e44_tmp, value->f_63c), 6);
      value4 = 6;
      if (entry == 0)
      {
        return;
      }
      prev_val4 = value->f_30;
    }
    else
    {
      prev_val4 = value->f_30;
    }
    if (value4 != prev_val4)
    {
      value->f_30 = value4;
    }
    handle = (void *) GT_LOAD_P(void, value->f_2c_ptr1);
    word = handle != value3;
    if (word)
    {
      GT_STORE_P(value->f_2c_ptr2 , (void *) value3);
      (void) word2;
    }
    else
    {
      (void) word2;
      value3 = handle;
    }
    handle = (void *) GT_LOAD_FN(GenVfn_000c8e44_3, GT_LOAD_P(GenVt_000c8e44_object6, object6->f_0)->f_20)(object6, value3);
    if (handle != 0)
    {
      if ((word || (value4 != prev_val4)) || (value->f_634 != '\0'))
      {
        gen_callee_a875ed_003304e0(value);
        gen_callee_b7816d_000c8bcc(value, object2, value5);
        value->f_634 = 0;
        gen_callee_bdf83c_0033057c(value);
        entry = (void *) GT_LOAD_P(GenVt_000c8e44_object2, object2->f_0);
      }
      else
      {
        entry = (void *) GT_LOAD_P(GenVt_000c8e44_object2, object2->f_0);
      }
      entry2 = (void *) GT_LOAD_FN(GenVfn_000c8e44_2, GT_LOAD_P(GenVt_000c8e44_object2, object2->f_0)->f_18)(object2, value->f_2c);
      if (entry2 != 0)
      {
        fvalue4 = (float) GT_LOAD_FN(GenVfn_000c8e44_4, GT_LOAD_P(GenVt_000c8e44_ptr, entry2->f_0)->f_50)(entry2);
        fvalue5 = GenAddF(value->f_5e8, value->f_608);
        fvalue2 = GenSubF(value->f_5e8, value->f_608);
        if (GenAddF(fvalue6, fvalue4) < fvalue5)
        {
          fvalue4 = GenAddF(fvalue4, fvalue3);
        }
        else
          if (GenAddF(fvalue6, fvalue2) < fvalue4)
        {
          fvalue4 = GenSubF(fvalue4, fvalue3);
        }
        if (fvalue5 <= fvalue4)
        {
          gen_callee_a875ed_003304e0(value);
          fvalue3 = value->f_608;
          fvalue = *((float *) (((u8 *) value) + (value->f_5d8 * 0x28) + 0x3c));
          value->f_5e0 = GenAddF(value->f_5e0, fvalue3);
          value->f_5e4 = GenAddF(value->f_5e4, fvalue3);
          value->f_5e8 = GenAddF(value->f_5e8, fvalue3);
          value->f_5d8 = value->f_5d8 + 1;
          value->f_5dc = value->f_5dc + 1;
          gen_callee_5d45ee_000c7eb0(value);
          result = gen_callee_aaea37_000c8988(value->f_5e0, fvalue, value, value4, 0, value->f_5d8_u32, value->f_5f0, gt_fpu_bits(value->f_5f4), value5);
          entry = ((void *) value) + (value->f_5dc * 0x28);
          value->f_5f0_u64 = result;
          fvalue = GenBitsF32((u32) entry->f_50);
          fvalue7 = GenBitsF32((u32) entry->f_54);
          value->f_635 = 1;
          value->f_5f8 = fvalue;
          value->f_5fc = fvalue7;
          gen_callee_bdf83c_0033057c(value);
        }
        else
          if (fvalue4 < fvalue2)
        {
          gen_callee_a875ed_003304e0(value);
          fvalue3 = value->f_608;
          fvalue7 = *((float *) (((u8 *) value) + (value->f_5dc * 0x28) + 0x3c));
          value->f_5e0 = GenSubF(value->f_5e0, fvalue3);
          value->f_5e4 = GenSubF(value->f_5e4, fvalue3);
          value->f_5e8 = GenSubF(value->f_5e8, fvalue3);
          value->f_5d8 = value->f_5d8 + (-1);
          value->f_5dc = value->f_5dc + (-1);
          gen_callee_5d45ee_000c7eb0(value);
          entry = ((void *) value) + (value->f_5d8 * 0x28);
          fvalue = GenBitsF32((u32) entry->f_54);
          value->f_5f0 = entry->f_50;
          value->f_5f4 = fvalue;
          result = gen_callee_aaea37_000c8988(value->f_5e4, fvalue7, value, value4, 0, value->f_5dc_u32, gt_fpu_bits(value->f_5f8), gt_fpu_bits(value->f_5fc), value5);
          value->f_5f8 = GenBitsF32((u32) result);
          value->f_635 = 1;
          gen_callee_bdf83c_0033057c(value);
        }
        gen_callee_a875ed_003304e0(value);
        gen_callee_d56c81_000c77f0(value, object2, handle, value5);
        gen_callee_bdf83c_0033057c(value);
        return;
      }
    }
  }
  return;
}
