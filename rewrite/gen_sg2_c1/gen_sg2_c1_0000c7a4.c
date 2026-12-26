/* GT PSP EBOOT 0x0000c7a4 - leaf helper */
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

void gen_sg2_c1_0000c7a4(GenObj_sg2_c1_arg0_d9f589 *value, GenObj_sg2_c1_arg1_df48ef *value2, void *value3, s32 value4, s32 value5, s32 value6)
{
  GenObj_sg2_c1_0000c7a4_tmp *entry;
  GenObj_sg2_c1_0000c7a4_tmp2 *entry2;
  GenObj_sg2_c1_0000c7a4_ptr *entry3;
  GenObj_sg2_c1_0000c7a4_ptr2 *entry4;
  GenObj_sg2_c1_0000c7a4_tmp *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  if (value2 != 0)
  {
    entry5 = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) ((value5 - value6) + (-1));
    if ((value6 < 1) || (0 < ((s32) (((u32)(__INTPTR_TYPE__) entry5)))))
    {
      if (((s32) (((u32)(__INTPTR_TYPE__) value3))) < ((s32) ((-((s32)(__INTPTR_TYPE__) value3)))))
      {
        entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (-((s32)(__INTPTR_TYPE__) value3));
      }
      else
      {
        entry2 = value3;
      }
      entry = gen_callee_882db4_001d9c94(value2);
      entry4 = ((void *) value) + 0x224;
      if (entry != ((void *) 0x18))
      {
        value2->f_e8 = 6;
        gen_callee_10835e_001da054(value2, 0x18);
        gen_callee_f72089_001da1bc(value2, 0x18);
        fvalue4 = 0.0f;
        fvalue = (float) gen_callee_1d4756_0000a024(0.0f, 0.0f, entry4, value2, 0xc, 0x30);
        fvalue = GenAddF(fvalue, fvalue4);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 10, 0x30);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 0x14, 0x27);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 8, 0x30);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 6, 0x30);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 0x16, 0x2e);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 4, 0x30);
        fvalue = GenAddF(fvalue, fvalue2);
        fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue4, entry4, value2, 2, 0x30);
        gen_callee_41d336_0000a024(GenAddF(fvalue, fvalue2), fvalue4, entry4, value2, 0, 0x30);
        fvalue3 = gen_callee_d49439_0000a0f8(GenBitsF32((u32) 0xc1c80000), 1.0f, GenBitsF32((u32) 0x3f666666), entry4, value2, 0x10, 0x30);
        fvalue3 = gen_callee_d49439_0000a0f8(fvalue3, 1.0f, GenBitsF32((u32) 0x3f666666), entry4, value2, 0xe, 0x30);
        gen_callee_d49439_0000a0f8(fvalue3, 1.0f, GenBitsF32((u32) 0x3f666666), entry4, value2, 0x12, 0x3a);
      }
      value2->f_e0 = value2->f_e0 | 0x4000;
      if (0x481907fe < ((s32) (((u32)(__INTPTR_TYPE__) entry2))))
      {
        gen_callee_a7eed1_001d75cc(value2, value->f_23c);
        entry2 = (void *) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0);
        entry5 = 0;
        while (1)
        {
          entry3 = ((void *) entry2) + ((0x2d - (gt_fpu_trunc_w(entry2->f_8) + (-1))) * 0x10);
          gen_callee_120544_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8_u32), gt_fpu_from_bits(entry3->f_c), value2, entry5);
          if ((((void *) entry5) + 2) == ((void *) ((s32) 0xe)))
            break;
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0);
          entry5 = ((void *) entry5) + 2;
        }

        gen_callee_7afcba_001d7078(gen_fdata_004de9f0, gen_fdata_004de9f4, gen_fdata_004de9f8, gen_fdata_004de9fc, value2, 0xe);
        gen_callee_7afcba_001d7078(gen_fdata_004de9f0, gen_fdata_004de9f4, gen_fdata_004de9f8, gen_fdata_004de9fc, value2, 0x10);
        gen_callee_7afcba_001d7078(gen_fdata_004de9f0, gen_fdata_004de9f4, gen_fdata_004de9f8, gen_fdata_004de9fc, value2, 0x12);
        return;
      }
      if (((s32) (((u32)(__INTPTR_TYPE__) entry2))) < 6000000)
      {
        entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry2) / 10);
        entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) GenSrem((s32)(__INTPTR_TYPE__) entry2, 10);
      }
      else
      {
        entry = (GenObj_sg2_c1_0000c7a4_tmp *) 599999;
        entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *) 9;
      }
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry2)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1)))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_300), gt_fpu_from_bits(entry2->f_304), gt_fpu_from_bits(entry2->f_308), gt_fpu_from_bits(entry2->f_30c), value2, 0);
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_300), gt_fpu_from_bits(entry2->f_304), gt_fpu_from_bits(entry2->f_308), gt_fpu_from_bits(entry2->f_30c), value2, 2);
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry) / 10) / 10);
      entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + (((GenSrem(((s32)(__INTPTR_TYPE__) entry) / 10, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 4);
      entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry2) / 10);
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_300), gt_fpu_from_bits(entry2->f_304), gt_fpu_from_bits(entry2->f_308), gt_fpu_from_bits(entry2->f_30c), value2, 6);
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry) / 6);
      entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry, 6) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 8);
      entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 10);
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) GenSrem(((s32)(__INTPTR_TYPE__) entry2) / 10, 10);
      if (entry2 == 0)
      {
        entry3 = (void *) gen_arru32_004de9f0;
      }
      else
      {
        entry3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000c7a4_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry2)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1)))) * 0x10))))) + 768);
      }
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8_u32), gt_fpu_from_bits(entry3->f_c), value2, 0xc);
      entry = (GenObj_sg2_c1_0000c7a4_tmp *) 9;
      entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *) 9;
      if (((s32) (((u32)(__INTPTR_TYPE__) entry5))) < 100)
      {
        entry2 = (GenObj_sg2_c1_0000c7a4_tmp2 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry5) / 10);
        entry = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) GenSrem((s32)(__INTPTR_TYPE__) entry5, 10);
      }
      entry5 = (GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + ((((s32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_0000c7a4_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)->f_8) + (-1))))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry5->f_300), gt_fpu_from_bits(entry5->f_304), gt_fpu_from_bits(entry5->f_308), gt_fpu_from_bits(entry5->f_30c), value2, 0xe);
      if (entry2 == 0)
      {
        entry3 = (void *) gen_arru32_004de9f0;
      }
      else
      {
        entry3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000c7a4_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) entry2) - (gt_fpu_trunc_w(*((float *) (((GenObj_sg2_c1_0000c7a4_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0) + 8))))) + (-1)))) * 0x10))))) + 768);
      }
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8_u32), gt_fpu_from_bits(entry3->f_c), value2, 0x10);
      entry3 = (void *) ((u8 *) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0) + ((0x3b - gt_fpu_trunc_w(*((float *) (((GenObj_sg2_c1_0000c7a4_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_c1_0000c7a4_ptr, entry4->f_0) + 8)))))) * 0x10));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8_u32), gt_fpu_from_bits(entry3->f_c), value2, 0x12);
      if (((s32)(__INTPTR_TYPE__) value3) < 0)
      {
        entry5 = (void *) (GT_LOAD_P(void, value->f_23c_ptr) + 0x40);
      }
      else
        if (((u32)(__INTPTR_TYPE__) value3) == ((u32) value4))
      {
        entry5 = (void *) (GT_LOAD_P(void, value->f_23c_ptr) + 0x60);
      }
      else
      {
        entry5 = (void *) GT_LOAD_P(void, value->f_23c_ptr);
      }
      gen_callee_a36ae0_001d75cc(value2, entry5);
      return;
    }
    value2->f_e0 = value2->f_e0 & 0xffffbfff;
  }
  return;
}
