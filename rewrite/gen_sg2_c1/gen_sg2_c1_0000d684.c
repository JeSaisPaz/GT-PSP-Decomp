/* GT PSP EBOOT 0x0000d684 - leaf helper */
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

void gen_sg2_c1_0000d684(GenObj_sg2_c1_arg0_9081af *value, GenObj_sg2_c1_arg1_df48ef *value2, void *value3, u32 value4, u32 value5, s32 value6)
{
  s32 result;
  u32 word;
  GenObj_sg2_c1_0000d684_tmp3 *entry;
  GenObj_sg2_c1_0000d684_ptr *entry2;
  GenObj_sg2_c1_0000d684_tmp4 *entry3;
  GenObj_sg2_c1_0000d684_ptr2 *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  u8 *handle;
  if (value2 == 0)
  {
    return;
  }
  handle = (u8 *) 0x14;
  if (value6 == 0)
  {
    handle = (u8 *) 0x12;
  }
  if (((s32) (__INTPTR_TYPE__) value3) < ((s32) (__INTPTR_TYPE__) (-((s32)(__INTPTR_TYPE__) value3))))
  {
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (-((s32)(__INTPTR_TYPE__) value3));
  }
  else
  {
    entry = value3;
  }
  entry4 = (void *) (((void *) value) + 0x224);
  result = gen_callee_0b0e40_001d9c94(value2);
  if (((u32)(__INTPTR_TYPE__) handle) != ((u32) result))
  {
    value2->f_e8 = 6;
    gen_callee_c57e48_001da054(value2, handle);
    gen_callee_dad1f4_001da1bc(value2, handle);
    fvalue3 = 0.0f;
    fvalue = (float) gen_callee_1d4756_0000a024(0.0f, 0.0f, entry4, value2, 0xc, 0x30);
    fvalue = GenAddF(fvalue, fvalue3);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 10, 0x30);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 0xe, 0x27);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 8, 0x30);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 6, 0x30);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 0x10, 0x2e);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 4, 0x30);
    fvalue = GenAddF(fvalue, fvalue2);
    fvalue2 = (float) gen_callee_41d336_0000a024(fvalue, fvalue3, entry4, value2, 2, 0x30);
    gen_callee_41d336_0000a024(GenAddF(fvalue, fvalue2), fvalue3, entry4, value2, 0, 0x30);
    if (value6 == 1)
    {
      gen_callee_41d336_0000a024(fvalue3, fvalue3, entry4, value2, 0x12, 0x2d);
      word = value2->f_e0;
    }
    else
      if (value6 == 2)
    {
      gen_callee_1d4756_0000a024(-19.0f, 0.5f, entry4, value2, 0x12, 0x2a);
      word = value2->f_e0;
    }
    else
    {
      word = value2->f_e0;
    }
    value2->f_e0 = word | 0x4000;
  }
  if (((s32) (__INTPTR_TYPE__) entry) < 0x481907ff)
  {
    if (((s32) (__INTPTR_TYPE__) entry) < 6000000)
    {
      handle = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry) / 10);
      entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) GenSrem((s32)(__INTPTR_TYPE__) entry, 10);
    }
    else
    {
      handle = (u8 *) 599999;
      entry = (GenObj_sg2_c1_0000d684_tmp3 *) 9;
    }
    fvalue4 = GenBitsF32((u32) 0xc1000000);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1)))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 0);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) handle, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 2);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) handle) / 10) / 10);
    entry3 = (GenObj_sg2_c1_0000d684_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + (((GenSrem(((s32)(__INTPTR_TYPE__) handle) / 10, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, 4);
    handle = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry) / 10);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 6);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) handle) / 6);
    entry3 = (GenObj_sg2_c1_0000d684_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) handle, 6) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry3->f_300), gt_fpu_from_bits(entry3->f_304), gt_fpu_from_bits(entry3->f_308), gt_fpu_from_bits(entry3->f_30c), value2, 8);
    handle = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry) / 10);
    entry = (GenObj_sg2_c1_0000d684_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), value2, 10);
    if (handle == 0)
    {
      fvalue4 = GenBitsF32((u32) 0x40000000);
    }
    handle = (u8 *)(__INTPTR_TYPE__) GenSrem((s32)(__INTPTR_TYPE__) handle, 10);
    if (handle == 0)
    {
      entry2 = (void *) gen_arru32_004de9f0;
    }
    else
    {
      entry2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000d684_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) handle)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1)))) * 0x10))))) + 0x300);
    }
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8), gt_fpu_from_bits(entry2->f_c), value2, 0xc);
    if (value6 == 1)
    {
      handle = (u8 *) 0x2d;
      if ((-1) < ((s32)(__INTPTR_TYPE__) value3))
      {
        handle = (u8 *) 0x2b;
      }
      entry2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) handle)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0)->f_8) + (-1)))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8), gt_fpu_from_bits(entry2->f_c), value2, 0x12);
      gen_callee_b8a0c3_001d6ea0(fvalue4, 0, GenBitsF32((u32) 0x41100000), GenBitsF32((u32) 0x41800000), value2, 0x12);
    }
    if ((-1) < ((s32)(__INTPTR_TYPE__) value3))
    {
      value5 = value4;
    }
  }
  else
  {
    entry = GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0);
    handle = 0;
    while (1)
    {
      entry2 = (void *) (((void *) entry) + ((0x2d - (gt_fpu_trunc_w(entry->f_8) + (-1))) * 0x10));
      gen_callee_120544_001d7078(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8), gt_fpu_from_bits(entry2->f_c), value2, handle);
      if ((((void *) handle) + 2) == ((void *) ((s32) 0xe)))
        break;
      entry = GT_LOAD_P(GenObj_sg2_c1_0000d684_tmp3, entry4->f_0);
      handle = ((void *) handle) + 2;
    }

    value5 = value->f_23c;
  }
  gen_callee_c519f7_001d75cc(value2, value5);
  return;
}
