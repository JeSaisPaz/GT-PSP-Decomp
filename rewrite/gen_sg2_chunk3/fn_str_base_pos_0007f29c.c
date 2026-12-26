/* GT PSP EBOOT 0x0007f29c - leaf helper */
#include "gen_sg2_chunk3.h"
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

void fn_str_base_pos_0007f29c(GenObj_sg2_chunk3_arg0_64664a *value, s32 value2)
{
  GenFrame_0007f29c frame;
  s16 *handle;
  GT_PTR32(u8) *handle2;
  u16 result;
  GenObj_sg2_chunk3_0007f29c_ptr3 *entry;
  GenObj_sg2_chunk3_0007f29c_tmp *entry2;
  GenObj_sg2_chunk3_0007f29c_tmp2 *entry3;
  s8 *handle3;
  GenObj_sg2_chunk3_0007f29c_fval *entry4;
  GenObj_sg2_chunk3_0007f29c_ptr5 *entry5;
  GenObj_sg2_chunk3_0007f29c_fval *entry6;
  u8 *handle4;
  u8 *handle5;
  u8 *handle6;
  GenObj_sg2_chunk3_0007f29c_ptr9 *entry7;
  GenObj_sg2_chunk3_0007f29c_ptr10 *entry8;
  GenObj_sg2_chunk3_0007f29c_tmp3 *entry9;
  GenObj_sg2_chunk3_0007f29c_ptr11 *entry10;
  GenObj_sg2_chunk3_0007f29c_tmp4 *entry11;
  s32 offset;
  u32 *handle7;
  float fvalue;
  float fvalue2;
  u32 word;
  u32 word2;
  float fvalue3;
  float fvalue4;
  s32 result2;
  if (value2 == 0)
  {
    return;
  }
  entry = gen_callee_5e255f_0006b8d4(value2);
  if (((u32)(__INTPTR_TYPE__) entry) == 0)
  {
    return;
  }
  entry10 = (void *) frame.f_90;
  handle2 = gen_tbl_004859b4;
  entry5 = (void *) entry10;
  do
  {
    entry8 = (void *) entry5;
    entry7 = (void *) handle2;
    handle4 = GT_LOAD_P(void, entry7->f_4);
    handle5 = GT_LOAD_P(void, entry7->f_8);
    handle6 = GT_LOAD_P(void, entry7->f_c);
    GT_STORE_P(entry8->f_0_ptr1 , GT_LOAD_P(void, entry7->f_0));
    GT_STORE_P(entry8->f_4 , handle4);
    GT_STORE_P(entry8->f_8 , handle5);
    GT_STORE_P(entry8->f_c , handle6);
    handle2 = ((void *) entry7) + 0x10;
    entry5 = (void *) (&entry8->f_10);
  }
  while ((((void *) entry7) + 0x10) != gen_tbl_004859f4);
  handle4 = GT_LOAD_P(void, entry7->f_18);
  handle5 = GT_LOAD_P(void, entry7->f_14);
  GT_STORE_P(entry8->f_10_ptr1 , GT_LOAD_P(void, gen_ptr_004859f4));
  GT_STORE_P(entry8->f_18 , handle4);
  GT_STORE_P(entry8->f_14 , handle5);
  result2 = gen_callee_f7e3a4_0006b8dc(value2);
  entry2 = (GenObj_sg2_chunk3_0007f29c_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (result2 * 0x26))) + 0x1710);
  entry11 = (void *) (&entry2->f_c);
  if (entry2->f_c == '\0')
  {
    entry3 = gen_callee_e30004_0006b8dc(value2);
    entry3 = (GenObj_sg2_chunk3_0007f29c_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) entry3) * 0x26))) + 0x1710);
    entry9 = (GenObj_sg2_chunk3_0007f29c_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) + 0xc);
    if (entry3->f_c == '\0')
    {
      entry3->f_c_u8 = 1;
      entry3 = (void *) GT_LOAD_FN(GenVfn_0007f29c_1, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_40)(entry);
      if (0 < ((u32)(__INTPTR_TYPE__) entry3))
      {
        do
        {
          handle3 = GT_LOAD_P(void, entry10->f_0);
          entry10 = (GenObj_sg2_chunk3_0007f29c_ptr11 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry10) + 4);
          if (((u32)(__INTPTR_TYPE__) handle3) == 0)
            goto label_1;
          entry3 = (void *) GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0);
          if ((*handle3) == '\0')
            goto label_2;
          result = GT_LOAD_FN(GenVfn_0007f29c_2, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_54)(entry, handle3);
          entry9->f_2 = result;
          entry9 = (GenObj_sg2_chunk3_0007f29c_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry9) + 2);
        }
        while (((void *) entry10) != frame.f_48);
        entry3 = (void *) GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0);
        goto label_2;
      }
      entry3 = (void *) GT_LOAD_FN(GenVfn_0007f29c_1, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_44)(entry);
      if (0 < ((u32)(__INTPTR_TYPE__) entry3))
      {
        do
        {
          handle3 = GT_LOAD_P(void, entry10->f_0);
          entry10 = (GenObj_sg2_chunk3_0007f29c_ptr11 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry10) + 4);
          if (((u32)(__INTPTR_TYPE__) handle3) == 0)
            break;
          entry3 = (void *) GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0);
          if ((*handle3) == '\0')
            goto label_2;
          result = GT_LOAD_FN(GenVfn_0007f29c_2, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_60)(entry, handle3);
          entry9->f_2 = result;
          entry9 = (GenObj_sg2_chunk3_0007f29c_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry9) + 2);
        }
        while (((void *) frame.f_48) != entry10);
      }
    }
  }
  label_1:
  entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);

  label_2:
  fvalue4 = 0.0f;

  entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry2->f_e);
  frame.f_120 = entry4->f_0;
  frame.f_11c = entry4->f_4;
  handle7 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0x16e0);
  frame.f_118 = entry4->f_8;
  frame.f_114 = entry4->f_c;
  entry5 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry2->f_10);
  frame.f_130 = entry5->f_0;
  frame.f_12c = entry5->f_4;
  frame.f_128 = entry5->f_8;
  frame.f_124 = (float) entry5->f_c;
  entry5 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry2->f_12);
  frame.f_140 = entry5->f_0;
  frame.f_13c = entry5->f_4;
  frame.f_138 = entry5->f_8;
  frame.f_134 = (float) entry5->f_c;
  frame.f_114 = 1.0f;
  frame.f_124 = fvalue4;
  fvalue = (float) gen_callee_a7fe58_00346744(&frame.f_130);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_130);
  frame.f_134 = fvalue4;
  fvalue = (float) gen_callee_a7fe58_00346744(&frame.f_140);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_140);
  gen_callee_cb9782_0034682c(&frame.f_160, &frame.f_140, &frame.f_130);
  frame.f_100 = frame.f_140;
  frame.f_fc = frame.f_13c;
  frame.f_f8 = frame.f_138;
  frame.f_f0 = frame.f_130;
  frame.f_f4 = frame.f_134;
  frame.f_e8 = frame.f_128;
  frame.f_ec = frame.f_12c;
  frame.f_e0 = frame.f_120;
  frame.f_110 = frame.f_160;
  frame.f_e4 = frame.f_124;
  frame.f_d8 = frame.f_118;
  frame.f_10c = frame.f_15c;
  frame.f_108 = frame.f_158;
  frame.f_dc = frame.f_11c;
  frame.f_150 = frame.f_160;
  frame.f_14c = frame.f_15c;
  frame.f_148 = frame.f_158;
  frame.f_d4 = frame.f_114;
  frame.f_144 = fvalue4;
  frame.f_104 = fvalue4;
  gen_callee_5515a5_003a13cc((GenObj_sg2_chunk3_arg0_64664a *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0xc18), &frame.f_110);
  gen_callee_49ebd4_0034b5e0((GenObj_sg2_chunk3_arg0_64664a *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0xc08), &frame.f_110);
  value->f_16e0 = value->f_16e0 | 3;
  if ((-1) < entry2->f_26)
  {
    entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, 0);
    frame.f_160 = entry4->f_0;
    frame.f_15c = entry4->f_4;
    frame.f_158 = entry4->f_8;
    frame.f_154 = entry4->f_c;
    entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry2->f_28);
    frame.f_150 = entry4->f_0;
    frame.f_14c = entry4->f_4;
    frame.f_148 = entry4->f_8;
    frame.f_144 = entry4->f_c;
    entry5 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry2->f_2a);
    frame.f_140 = entry5->f_0;
    frame.f_13c = entry5->f_4;
    frame.f_138 = entry5->f_8;
    frame.f_134 = (float) entry5->f_c;
    value->f_c90 = GenAddF(frame.f_154, 1.0f);
    frame.f_154 = 1.0f;
    frame.f_144 = fvalue4;
    fvalue = (float) gen_callee_8143cb_00346744(&frame.f_150);
    gen_callee_43ea9b_003466a0(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_150);
    frame.f_134 = fvalue4;
    fvalue = (float) gen_callee_a7fe58_00346744(&frame.f_140);
    gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_140);
    gen_callee_49e539_0034682c(&frame.f_110, &frame.f_140, &frame.f_150);
    frame.f_c0 = frame.f_140;
    frame.f_bc = frame.f_13c;
    frame.f_b8 = frame.f_138;
    frame.f_b0 = frame.f_150;
    frame.f_b4 = frame.f_134;
    frame.f_a8 = frame.f_148;
    frame.f_ac = frame.f_14c;
    frame.f_a0 = frame.f_160;
    frame.f_d0 = frame.f_110;
    frame.f_a4 = frame.f_144;
    frame.f_98 = frame.f_158;
    frame.f_cc = frame.f_10c;
    frame.f_9c = frame.f_15c;
    frame.f_120 = frame.f_110;
    frame.f_11c = frame.f_10c;
    frame.f_c8 = frame.f_108;
    frame.f_118 = frame.f_108;
    frame.f_94 = frame.f_154;
    frame.f_114 = fvalue4;
    frame.f_c4 = fvalue4;
    gen_callee_dcae5e_0007e2cc(&frame.f_130, &frame.f_d0);
    value->f_c3c = GenBitsF32((u32) frame.f_130);
    value->f_c48 = frame.f_124;
    value->f_c40 = GenBitsF32((u32) frame.f_12c);
    value->f_c44 = GenBitsF32((u32) frame.f_128);
    value->f_16e0 = value->f_16e0 | 0x40;
  }
  if ((-1) < entry2->f_14)
  {
    entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, 0);
    frame.f_110 = entry4->f_0;
    frame.f_10c = entry4->f_4;
    frame.f_108 = entry4->f_8;
    frame.f_104 = entry4->f_c;
    value->f_c60 = GenMulF(frame.f_110, 0.017453292f);
    value->f_c68 = GenMulF(frame.f_10c, 0.017453292f);
    value->f_16e0 = value->f_16e0 | 0x2000;
  }
  if ((-1) < entry2->f_2c)
  {
    entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, 0);
    frame.f_110 = entry4->f_0;
    frame.f_10c = entry4->f_4;
    frame.f_108 = entry4->f_8;
    frame.f_104 = entry4->f_c;
    value->f_c70 = frame.f_110;
    value->f_c6c = frame.f_110;
    fvalue = frame.f_10c;
    if (frame.f_10c <= fvalue4)
    {
      fvalue = fvalue4;
    }
    value->f_c7c = fvalue;
    fvalue = frame.f_108;
    if (frame.f_108 <= fvalue4)
    {
      fvalue = fvalue4;
    }
    value->f_c80 = fvalue;
    value->f_c88 = frame.f_104;
    value->f_16e0 = value->f_16e0 | 0x780;
  }
  if ((-1) < entry2->f_2e)
  {
    entry4 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, 0);
    frame.f_110 = entry4->f_0;
    frame.f_10c = entry4->f_4;
    frame.f_108 = entry4->f_8;
    frame.f_104 = entry4->f_c;
    value->f_c8c = frame.f_110;
    value->f_16c0 = (value->f_16c0 & 0xffffc3ff) | ((gt_fpu_trunc_w(GenAddF(frame.f_10c, 0.5f)) & 0xfU) << 10);
    *handle7 = (*handle7) | 0x1800;
  }
  if ((-1) < entry2->f_30)
  {
    entry5 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, 0);
    word2 = entry5->f_4;
    word = entry5->f_8;
    fvalue2 = entry5->f_c;
    value->f_cd0 = GenBitsF32((u32) entry5->f_0);
    value->f_cdc = fvalue2;
    value->f_cd4 = GenBitsF32((u32) word2);
    value->f_cd8 = GenBitsF32((u32) word);
    *handle7 = (*handle7) | 0x4000;
  }
  offset = 0;
  fvalue = 0.017453292f;
  entry4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0xda8);
  entry2 = (void *) value;
  entry3 = (void *) value;
  entry9 = (GenObj_sg2_chunk3_0007f29c_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0x1074);
  do
  {
    offset = offset + 1;
    entry6 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) entry11->f_a);
    frame.f_110 = entry6->f_0;
    frame.f_10c = entry6->f_4;
    frame.f_108 = entry6->f_8;
    frame.f_104 = entry6->f_c;
    handle = (void *) (((void *) entry11) + 0x12);
    entry11 = ((void *) entry11) + 0x10;
    entry6 = (void *) GT_LOAD_FN(GenVfn_0007f29c_3, GT_LOAD_P(GenVt_0007f29c_ptr3, entry->f_0)->f_c4)(entry, 0, (s32) (*handle));
    frame.f_120 = entry6->f_0;
    frame.f_11c = entry6->f_4;
    frame.f_118 = entry6->f_8;
    frame.f_114 = entry6->f_c;
    gen_callee_b2c2d6_003a1174(entry9, &frame.f_110);
    fvalue4 = frame.f_120;
    frame.f_120 = (float) gen_callee_7d83b7_0036328c(GenAddF(entry3->f_16fc, GenMulF(GenMulF(GenAddF(frame.f_120, entry3->f_170c), 0.5f), value->f_16f8)), GenBitsF32((u32) 0x43b40000));
    fvalue3 = GenMulF(fvalue4, fvalue);
    entry3->f_16fc = frame.f_120;
    entry3->f_170c = fvalue4;
    entry3 = ((void *) entry3) + 4;
    entry2->f_1060 = GenMulF(frame.f_120, fvalue);
    entry2->f_1068 = GenMulF(frame.f_11c, fvalue);
    entry2->f_1064 = GenMulF(frame.f_118, fvalue);
    entry2->f_106c = fvalue3;
    entry2 = ((void *) entry2) + 0x24;
    entry4->f_0 = fvalue3;
    entry4 = ((void *) entry4) + 0xb8;
    entry9 = ((void *) entry9) + 0x24;
  }
  while (offset != 4);
  *handle7 = (*handle7) | 0x1c;
  return;
}
