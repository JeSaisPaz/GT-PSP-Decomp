/* GT PSP EBOOT 0x0000ecec - leaf helper */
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

void gen_sg2_c1_0000ecec(GenObj_sg2_c1_arg0_a4dd4d *value)
{
  GenFrame_0000ecec frame;
  GenObj_sg2_c1_0000ecec_tmp *entry;
  GenObj_sg2_c1_0000ecec_tmp2 *entry2;
  GenObj_sg2_c1_0000ecec_ptr *entry3;
  GenObj_sg2_c1_0000ecec_tmp3 *entry4;
  u32 offset;
  GenObj_sg2_c1_0000ecec_ptr2 *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry4 = GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp3, value->f_40);
  if (entry4 != 0)
  {
    entry = gen_callee_882db4_001d9c94(entry4);
    entry5 = (void *) (&value->f_220);
    if (entry != ((void *) ((s32) 0xe)))
    {
      entry4->f_e8 = 6;
      gen_callee_10835e_001da054(entry4, 0xe);
      gen_callee_f72089_001da1bc(entry4, 0xe);
      fvalue2 = 0.0f;
      fvalue = (float) gen_callee_1d4756_0000a024(0.0f, 0.0f, entry5, entry4, 0, 0x41);
      fvalue3 = GenAddF(GenAddF(fvalue, 1.0f), fvalue2);
      fvalue = (float) gen_callee_41d336_0000a024(fvalue3, fvalue2, entry5, entry4, 2, 0x4d);
      fvalue3 = GenAddF(fvalue3, GenAddF(fvalue, 3.0f));
      fvalue = (float) gen_callee_41d336_0000a024(fvalue3, fvalue2, entry5, entry4, 4, 0x30);
      fvalue3 = GenAddF(fvalue3, GenAddF(fvalue, 1.0f));
      fvalue = (float) gen_callee_41d336_0000a024(fvalue3, fvalue2, entry5, entry4, 6, 0x30);
      fvalue3 = GenAddF(fvalue3, fvalue);
      fvalue = (float) gen_callee_41d336_0000a024(fvalue3, fvalue2, entry5, entry4, 8, 0x3a);
      fvalue3 = GenAddF(fvalue3, fvalue);
      fvalue = (float) gen_callee_41d336_0000a024(fvalue3, fvalue2, entry5, entry4, 10, 0x30);
      gen_callee_41d336_0000a024(GenAddF(fvalue3, GenAddF(fvalue, 1.0f)), fvalue2, entry5, entry4, 0xc, 0x30);
    }
    gen_callee_173605_00477018(frame.f_40);
    offset = (u32) frame.f_3a;
    if (((s32) offset) < 0xc)
    {
      entry2 = GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp2, value->f_220);
      fvalue = entry2->f_8;
      entry = (GenObj_sg2_c1_0000ecec_tmp *) 0x42;
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp2, value->f_220);
      fvalue = entry2->f_8;
      offset = offset - 0xc;
      entry = (GenObj_sg2_c1_0000ecec_tmp *) 0x51;
    }
    entry3 = (void *) (((void *) entry2) + (((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - gt_fpu_trunc_w(fvalue))) * 0x10));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8), gt_fpu_from_bits(entry3->f_c), entry4, 0);
    entry = (GenObj_sg2_c1_0000ecec_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)) + ((((((s32) offset) / 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry4, 4);
    entry = (GenObj_sg2_c1_0000ecec_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)) + (((GenSrem((s32) offset, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry4, 6);
    offset = (u32) (((u64) (((s64) ((s32) ((u32) frame.f_38))) * 0x66666667)) >> 0x22);
    entry = (GenObj_sg2_c1_0000ecec_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)) + (((offset - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry4, 10);
    entry = (GenObj_sg2_c1_0000ecec_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)) + ((((((u32) frame.f_38) + (offset * (-10))) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000ecec_tmp, entry5->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry4, 0xc);
  }
  return;
}
