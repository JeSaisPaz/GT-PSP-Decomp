/* GT PSP EBOOT 0x0000e198 - leaf helper */
#include "gen_sg2_chunk1.h"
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

void gen_sg2_chunk1_0000e198(GenObj_sg2_chunk1_arg0_d17be3 *value, GenObj_sg2_chunk1_arg1_df48ef *value2, s32 value3, u32 value4)
{
  u8 word;
  GenObj_sg2_chunk1_0000e198_tmp *entry;
  GenObj_sg2_chunk1_0000e198_fval *entry2;
  GenObj_sg2_chunk1_0000e198_tmp2 *entry3;
  GenObj_sg2_chunk1_0000e198_ptr *entry4;
  GenObj_sg2_chunk1_0000e198_ptr2 *entry5;
  s32 slot;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  u64 result;
  s32 word2;
  if (value2 == 0)
  {
    return;
  }
  entry5 = (GenObj_sg2_chunk1_0000e198_ptr2 *) (&value->f_224);
  if (gen_callee_0b0e40_001d9c94(value2) != 0xe)
  {
    entry2 = (GenObj_sg2_chunk1_0000e198_fval *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224);
    fvalue = entry2->f_4;
    fvalue6 = entry2->f_0;
    fvalue2 = 0.0f;
    fvalue5 = GenBitsF32(((u32 *) entry2)[((gt_fpu_trunc_w(entry2->f_8) - 1) * (-4)) + 0xc3]);
    value2->f_e8 = 6;
    fvalue5 = GenMulF(fvalue5, fvalue);
    gen_callee_10835e_001da054(value2, 0xe);
    gen_callee_f72089_001da1bc(value2, 0xe);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 0xc);
    fvalue = GenMulF(fvalue6, entry->f_308);
    fvalue3 = GenAddF(fvalue, fvalue2);
    gen_callee_b8a0c3_001d6ea0(fvalue2, fvalue2, fvalue, fvalue5, value2, 0xc);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 10);
    fvalue = GenMulF(fvalue6, entry->f_308);
    fvalue4 = GenAddF(fvalue3, fvalue);
    gen_callee_b8a0c3_001d6ea0(fvalue3, fvalue2, fvalue, fvalue5, value2, 10);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 8);
    fvalue = GenMulF(fvalue6, entry->f_308);
    fvalue3 = GenAddF(fvalue4, fvalue);
    gen_callee_b8a0c3_001d6ea0(fvalue4, fvalue2, fvalue, fvalue5, value2, 8);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 6);
    fvalue = GenMulF(fvalue6, entry->f_308);
    fvalue4 = GenAddF(fvalue3, fvalue);
    gen_callee_b8a0c3_001d6ea0(fvalue3, fvalue2, fvalue, fvalue5, value2, 6);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 4);
    fvalue = GenMulF(fvalue6, entry->f_308);
    fvalue3 = GenAddF(fvalue4, fvalue);
    gen_callee_b8a0c3_001d6ea0(fvalue4, fvalue2, fvalue, fvalue5, value2, 4);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 2);
    fvalue = GenMulF(fvalue6, entry->f_308);
    gen_callee_b8a0c3_001d6ea0(fvalue3, fvalue2, fvalue, fvalue5, value2, 2);
    entry = (GenObj_sg2_chunk1_0000e198_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp, value->f_224)->f_8) - 1) * (-0x10)));
    gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 0);
    gen_callee_b8a0c3_001d6ea0(GenAddF(fvalue3, fvalue), fvalue2, GenMulF(fvalue6, entry->f_308), fvalue5, value2, 0);
    value2->f_e0 = value2->f_e0 | 0x4000;
  }
  if (value3 < 0)
  {
    entry3 = GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0);
    slot = 0;
    do
    {
      entry4 = (GenObj_sg2_chunk1_0000e198_ptr *) (((u8 *) entry3) + ((0x2d - (gt_fpu_trunc_w(entry3->f_8) - 1)) * 0x10));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry4->f_0), gt_fpu_from_bits(entry4->f_4), gt_fpu_from_bits(entry4->f_8), gt_fpu_from_bits(entry4->f_c), value2, slot);
      entry3 = GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0);
      slot = slot + 2;
    }
    while (slot != 6);
    slot = 6;
    while (1)
    {
      entry4 = (GenObj_sg2_chunk1_0000e198_ptr *) (((u8 *) entry3) + ((0x2d - (gt_fpu_trunc_w(entry3->f_8) - 1)) * 0x10));
      gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry4->f_0), gt_fpu_from_bits(entry4->f_4), 0.0f, 0.0f, value2, slot);
      if ((slot + 2) == 0xe)
        break;
      entry3 = GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0);
      slot = slot + 2;
    }

    value4 = value->f_23c;
  }
  else
  {
    if (9999999 < value3)
    {
      value3 = 9999999;
    }
    slot = 0;
    word = 0;
    do
    {
      result = gen_callee_f3516b_00373cd8(value3, 10);
      word2 = (s32) (result >> 0x20);
      value3 = (s32) result;
      if (word)
      {
        entry3 = (GenObj_sg2_chunk1_0000e198_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0)) + ((word2 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0)->f_8) - 1)) * 0x10));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), 0.0f, 0.0f, value2, slot);
      }
      else
      {
        entry3 = (GenObj_sg2_chunk1_0000e198_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0)) + ((word2 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000e198_tmp2, entry5->f_0)->f_8) - 1)) * 0x10));
        gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, slot);
      }
      slot = slot + 2;
      if (value3 < 1)
      {
        word = 1;
      }
    }
    while (slot != 0xe);
  }
  gen_callee_c519f7_001d75cc(value2, value4);
  return;
}
