/* GT PSP EBOOT 0x0000c010 - leaf helper */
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

void gen_sg2_chunk1_0000c010(GenObj_sg2_chunk1_arg0_c2f105 *value, GenObj_sg2_chunk1_arg1_df48ef *value2, s32 value3)
{
  GenObj_sg2_chunk1_0000c010_tmp *entry;
  GenObj_sg2_chunk1_0000c010_fval *entry2;
  GenObj_sg2_chunk1_0000c010_tmp2 *entry3;
  s32 idx;
  s32 slot;
  s32 qhi;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  if (value2 != 0)
  {
    idx = gen_callee_0b0e40_001d9c94(value2);
    if (idx != 0xe)
    {
      entry2 = (GenObj_sg2_chunk1_0000c010_fval *) GT_LOAD_P(GenObj_sg2_chunk1_0000c010_tmp2, value->f_218);
      fvalue2 = entry2->f_4;
      fvalue4 = entry2->f_0;
      fvalue3 = 0.0f;
      fvalue = GenBitsF32(((u32 *) entry2)[((gt_fpu_trunc_w(entry2->f_8) - 1) * (-4)) + 0xc3]);
      value2->f_e8 = 6;
      fvalue = GenMulF(GenDivF(fvalue2, 1.5f), fvalue);
      gen_callee_10835e_001da054(value2, 0xe);
      gen_callee_f72089_001da1bc(value2, 0xe);
      entry = (GenObj_sg2_chunk1_0000c010_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000c010_tmp2, value->f_218)) + ((gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000c010_tmp2, value->f_218)->f_8) - 1) * (-0x10)));
      gen_callee_c07e67_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), fvalue3, fvalue3, value2, 0xc);
      fvalue2 = GenMulF(GenDivF(fvalue4, 1.5f), entry->f_308);
      gen_callee_b8a0c3_001d6ea0(fvalue3, fvalue3, fvalue2, fvalue, value2, 0xc);
      slot = 10;
      do
      {
        fvalue3 = GenAddF(fvalue3, fvalue2);
        gen_callee_f4s_001d7078(gen_fdata_004de9f0, gen_fdata_004de9f4, gen_fdata_004de9f8, gen_fdata_004de9fc, value2, slot);
        gen_callee_b8a0c3_001d6ea0(fvalue3, 0.0f, fvalue2, fvalue, value2, slot);
        slot = slot - 2;
      }
      while (slot != (-2));
    }
    if (9999999 < value3)
    {
      value3 = 9999999;
    }
    idx = 0;
    slot = 0;
    do
    {
      if ((idx == 0) || (0 < value3))
      {
        entry3 = (GenObj_sg2_chunk1_0000c010_tmp2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000c010_tmp2, value->f_218)) + ((GenSrem(value3, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000c010_tmp2, value->f_218)->f_8) - 1)) * 0x10));
        gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, slot);
        qhi = (s32) (((u64) (((s64) value3) * 0x66666667)) >> 0x20);
      }
      else
      {
        gen_callee_f4s_001d7078(gen_fdata_004de9f0, gen_fdata_004de9f4, gen_fdata_004de9f8, gen_fdata_004de9fc, value2, slot);
        qhi = (s32) (((u64) (((s64) value3) * 0x66666667)) >> 0x20);
      }
      idx = idx + 1;
      slot = slot + 2;
      value3 = (qhi >> 2) - (value3 >> 0x1f);
    }
    while (idx != 7);
    value2->f_e0 = value2->f_e0 | 0x4000;
  }
  return;
}
