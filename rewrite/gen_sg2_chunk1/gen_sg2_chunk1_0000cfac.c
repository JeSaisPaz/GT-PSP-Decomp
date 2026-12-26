/* GT PSP EBOOT 0x0000cfac - leaf helper */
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

void gen_sg2_chunk1_0000cfac(GenObj_sg2_chunk1_arg0_4e93ee *value, GenObj_sg2_chunk1_arg1_df48ef *value2, s32 value3, s32 value4, s32 value5, s32 value6)
{
  u8 word;
  GenObj_sg2_chunk1_0000cfac_tmp *entry;
  GenObj_sg2_chunk1_0000cfac_ptr *entry2;
  GenObj_sg2_chunk1_0000cfac_fval *entry3;
  GenObj_sg2_chunk1_0000cfac_tmp2 *entry4;
  GenObj_sg2_chunk1_0000cfac_ptr2 *entry5;
  s32 rem_laps;
  s32 abs_val;
  s32 cur_val;
  s32 digit;
  s32 slot;
  s32 tens;
  s32 ones;
  void *color_ptr;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  u64 result;
  if (value2 != 0)
  {
    rem_laps = (value5 - value6) - 1;
    if (0 < rem_laps)
    {
      entry3 = (GenObj_sg2_chunk1_0000cfac_fval *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224);
      entry5 = (GenObj_sg2_chunk1_0000cfac_ptr2 *) (&value->f_224);
      fvalue7 = entry3->f_0;
      if (value3 < (-value3))
      {
        abs_val = -value3;
      }
      else
      {
        abs_val = value3;
      }
      fvalue6 = GenMulF(GenBitsF32(((u32 *) entry3)[((gt_fpu_trunc_w(entry3->f_8) - 1) * (-4)) + 0xc3]), entry3->f_4);
      if (gen_callee_0b0e40_001d9c94(value2) != 0x14)
      {
        value2->f_e8 = 6;
        gen_callee_10835e_001da054(value2, 0x14);
        gen_callee_f72089_001da1bc(value2, 0x14);
        fvalue2 = 0.0f;
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), 0.0f, 0.0f, value2, 0xc);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        fvalue4 = GenAddF(fvalue3, fvalue2);
        gen_callee_b8a0c3_001d6ea0(fvalue2, fvalue2, fvalue3, fvalue6, value2, 0xc);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 10);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        fvalue5 = GenAddF(fvalue4, fvalue3);
        gen_callee_b8a0c3_001d6ea0(fvalue4, fvalue2, fvalue3, fvalue6, value2, 10);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 8);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        fvalue4 = GenAddF(fvalue5, fvalue3);
        gen_callee_b8a0c3_001d6ea0(fvalue5, fvalue2, fvalue3, fvalue6, value2, 8);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 6);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        fvalue5 = GenAddF(fvalue4, fvalue3);
        gen_callee_b8a0c3_001d6ea0(fvalue4, fvalue2, fvalue3, fvalue6, value2, 6);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 4);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        fvalue4 = GenAddF(fvalue5, fvalue3);
        gen_callee_b8a0c3_001d6ea0(fvalue5, fvalue2, fvalue3, fvalue6, value2, 4);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 2);
        fvalue3 = GenMulF(fvalue7, entry->f_308);
        gen_callee_b8a0c3_001d6ea0(fvalue4, fvalue2, fvalue3, fvalue6, value2, 2);
        entry = (GenObj_sg2_chunk1_0000cfac_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp, value->f_224)->f_8) - 1) * (-0x10)));
        gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue2, fvalue2, value2, 0);
        gen_callee_b8a0c3_001d6ea0(GenAddF(fvalue4, fvalue3), fvalue2, GenMulF(fvalue7, entry->f_308), fvalue6, value2, 0);
        fvalue = gen_callee_d49439_0000a0f8(GenBitsF32((u32) 0xc1c80000), 1.0f, GenBitsF32((u32) 0x3f666666), entry5, value2, 0x10, 0x30);
        fvalue = gen_callee_d49439_0000a0f8(fvalue, 1.0f, GenBitsF32((u32) 0x3f666666), entry5, value2, 0xe, 0x30);
        gen_callee_d49439_0000a0f8(fvalue, 1.0f, GenBitsF32((u32) 0x3f666666), entry5, value2, 0x12, 0x3a);
      }
      value2->f_e0 = value2->f_e0 | 0x4000;
      cur_val = 9999999;
      if (abs_val < 10000000)
      {
        if (abs_val < (-abs_val))
        {
          cur_val = -abs_val;
        }
        else
        {
          cur_val = abs_val;
        }
      }
      word = 0;
      slot = 0;
      do
      {
        result = gen_callee_f3516b_00373cd8(cur_val, 10);
        digit = (s32) (result >> 0x20);
        cur_val = (s32) result;
        if (word)
        {
          entry4 = (GenObj_sg2_chunk1_0000cfac_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)) + ((digit - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)->f_8) - 1)) * 0x10));
          gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry4->f_300), gt_fpu_from_bits(entry4->f_304), 0.0f, 0.0f, value2, slot);
        }
        else
        {
          entry4 = (GenObj_sg2_chunk1_0000cfac_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)) + ((digit - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)->f_8) - 1)) * 0x10));
          gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry4->f_300), gt_fpu_from_bits(entry4->f_304), gt_fpu_from_bits(entry4->f_308), gt_fpu_from_bits(entry4->f_30c), value2, slot);
        }
        slot = slot + 2;
        if (cur_val < 1)
        {
          word = 1;
        }
      }
      while (slot != 0xe);
      ones = 9;
      tens = 9;
      if (rem_laps < 100)
      {
        tens = rem_laps / 10;
        ones = GenSrem(rem_laps, 10);
      }
      entry4 = (GenObj_sg2_chunk1_0000cfac_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)) + ((ones - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)->f_8) - 1)) * 0x10));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry4->f_300), gt_fpu_from_bits(entry4->f_304), gt_fpu_from_bits(entry4->f_308), gt_fpu_from_bits(entry4->f_30c), value2, 0xe);
      if (tens == 0)
      {
        entry2 = (GenObj_sg2_chunk1_0000cfac_ptr *) (void *) gen_arru32_004de9f0;
      }
      else
      {
        entry2 = (GenObj_sg2_chunk1_0000cfac_ptr *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)) + ((tens - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)->f_8) - 1)) * 0x10) + 0x300);
      }
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8_u32), gt_fpu_from_bits(entry2->f_c), value2, 0x10);
      entry2 = (GenObj_sg2_chunk1_0000cfac_ptr *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)) + ((0x3b - gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_ptr, entry5->f_0)->f_8)) * 0x10));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8_u32), gt_fpu_from_bits(entry2->f_c), value2, 0x12);
      if (value3 < 1)
      {
        color_ptr = (void *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp2, value->f_23c);
      }
      else if (value3 == value4)
      {
        color_ptr = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp2, value->f_23c)) + 0x60);
      }
      else
      {
        color_ptr = (void *) GT_LOAD_P(GenObj_sg2_chunk1_0000cfac_tmp2, value->f_23c);
      }
      gen_callee_a36ae0_001d75cc(value2, color_ptr);
      return;
    }
    value2->f_e0 = value2->f_e0 & 0xffffbfff;
  }
  return;
}
