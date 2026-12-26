/* GT PSP EBOOT 0x0000c3dc - leaf helper */
#include "gen_sg2_c1.h"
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

void gen_sg2_c1_0000c3dc(u8 *value, GenObj_sg2_c1_arg1_c8e0f0 *value2, s32 value3, s32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  s32 state;
  GenObj_sg2_c1_0000c3dc_ptr *entry;
  s32 state2;
  GenObj_sg2_c1_0000c3dc_ptr2 *entry2;
  GenObj_sg2_c1_0000c3dc_tmp3 *entry3;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  if (value2 == 0)
  {
    return;
  }
  if (value3 < 1)
  {
    entry3 = 0;
    offset = 1;
    if (value5 != '\0')
      goto label_1;
  }
  else
  {
    entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *) 9;
    offset = 9;
    if (99 < value3)
      goto label_1;
  }
  entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *)(__INTPTR_TYPE__) (value3 / 10);
  offset = GenSrem(value3, 10);
  label_1:
  if (99 < value4)
  {
    value4 = 99;
  }

  state2 = 10;
  if (value4 < 1)
  {
    state2 = 4;
  }
  entry2 = (void *) (value + 0x224);
  state = gen_callee_0b0e40_001d9c94(value2);
  if (state2 != state)
  {
    value2->f_e8 = 6;
    gen_callee_10835e_001da054(value2, state2);
    gen_callee_f72089_001da1bc(value2, state2);
    if (value4 < 1)
    {
      fvalue = (float) gen_callee_1d4756_0000a024(20.0f, 0.0f, entry2, value2, 0, 0x30);
      gen_callee_3bb9b0_0000a024(GenAddF(fvalue, 20.0f), 0.0f, entry2, value2, 2, 0x30);
    }
    else
    {
      fvalue7 = 0.0f;
      fvalue = (float) gen_callee_1d4756_0000a024(0.0f, 0.0f, entry2, value2, 0, 0x30);
      fvalue = GenAddF(fvalue, fvalue7);
      fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue7, entry2, value2, 2, 0x30);
      fvalue = GenAddF(fvalue, fvalue2);
      fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue7, entry2, value2, 4, 0x2f);
      fvalue = GenAddF(fvalue, fvalue2);
      fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue7, entry2, value2, 6, 0x30);
      gen_callee_41d336_0000a024(GenAddF(fvalue, fvalue2), fvalue7, entry2, value2, 8, 0x30);
    }
  }
  if (entry3 == 0)
  {
    entry = (void *) gen_arru32_004de9f0;
  }
  else
  {
    entry = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000c3dc_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry3)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)->f_8) + (-1)))) * 0x10))))) + 0x300);
  }
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8), gt_fpu_from_bits(entry->f_c), value2, 0);
  entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)) + (((offset - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)->f_8) + (-1))) * 0x10)));
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, 2);
  if (value4 < 10)
  {
    if (value4 < 1)
    {
      return;
    }
    entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)) + (((value4 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, 6);
    fvalue3 = GenBitsF32((u32) gen_data_004de9f4);
    fvalue4 = GenBitsF32((u32) gen_data_004de9f0);
    fvalue5 = GenBitsF32((u32) gen_data_004de9fc);
    fvalue6 = GenBitsF32((u32) gen_data_004de9f8);
  }
  else
  {
    entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)) + ((((value4 / 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, 6);
    entry3 = (GenObj_sg2_c1_0000c3dc_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)) + (((GenSrem(value4, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c3dc_tmp3, entry2->f_0)->f_8) + (-1))) * 0x10)));
    fvalue3 = GenBitsF32((u32) entry3->f_304);
    fvalue4 = GenBitsF32((u32) entry3->f_300);
    fvalue5 = GenBitsF32((u32) entry3->f_30c);
    fvalue6 = GenBitsF32((u32) entry3->f_308);
  }
  gen_callee_7afcba_001d7078(fvalue4, fvalue3, fvalue6, fvalue5, value2, 8);
  return;
}
