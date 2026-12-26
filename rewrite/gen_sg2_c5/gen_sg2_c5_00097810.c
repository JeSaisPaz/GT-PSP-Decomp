/* GT PSP EBOOT 0x00097810 - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_00097810(GenObj_sg2_c5_arg0_7b248b *value, u32 value2)
{
  GenFrame_00097810 frame;
  u8 word;
  GenObj_sg2_c5_00097810_fval *entry;
  u32 word2;
  s32 offset;
  GenObj_sg2_c5_00097810_ptr *entry2;
  s32 offset2;
  GenObj_sg2_c5_00097810_ptr2 *entry3;
  float *handle;
  u32 offset3;
  s32 offset4;
  GenObj_sg2_c5_00097810_tmp6 *entry4;
  GenObj_sg2_c5_00097810_tmp7 *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  frame.f_50 = value2 & 0xff;
  if (((GT_LOAD_P(GenObj_sg2_c5_00097810_tmp7, value->f_58) != 0) && ((entry5 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097810_tmp7, value->f_58)->f_10_ptr1), entry5 != 0))) && (GT_LOAD_P(GenObj_sg2_c5_00097810_tmp6, value->f_b88) != 0))
  {
    frame.f_94[0] = 0.0f;
    entry = (void *) frame.f_94;
    while (1)
    {
      entry->f_4 = 1.0f;
      entry->f_8 = 0.0f;
      (*(u8 *) (void *) &entry->f_c) = 0;
      entry = ((void *) entry) + 0x10;
      if (((void *) entry) == (&frame.f_54))
        break;
      entry->f_0 = 0.0f;
    }

    word = 0;
    entry2 = GT_LOAD_P(GenObj_sg2_c5_00097810_ptr, value->f_b04);
    offset2 = 0;
    entry = (void *) frame.f_94;
    handle = frame.f_94;
    while (1)
    {
      GT_LOAD_FN(GenVfn_00097810_1, GT_LOAD_P(GenVt_00097810_ptr, entry2->f_0)->f_a8)(entry2, entry, offset2);
      fvalue = *handle;
      handle = (float *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 16);
      if (0.0f < fvalue)
      {
        word = 1;
      }
      if ((offset2 + 1) == 4)
        break;
      entry2 = GT_LOAD_P(GenObj_sg2_c5_00097810_ptr, value->f_b04);
      offset2 = offset2 + 1;
      entry = ((void *) entry) + 0x10;
    }

    if (word)
    {
      entry4 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_00097810_tmp6, value->f_b88)->f_68_ptr1);
      GT_STORE_P(frame.f_a0 , gen_tbl_004be260);
      frame.f_98 = 0.0f;
      GT_STORE_P(entry4->f_4_ptr3 , (void *) (&frame.f_a0));
      offset2 = entry5->f_38;
      GT_STORE_P(frame.f_9c , entry4);
      if (0 < offset2)
      {
        offset3 = 0;
        offset4 = 0;
        offset = frame.f_50 * 4;
        fvalue = 180.0f;
        do
        {
          word2 = offset3 & 3;
          fvalue4 = frame.f_94[word2 * 4];
          if (0.0f < fvalue4)
          {
            offset2 = entry5->f_3c;
            gen_callee_219165_003529a0();
            entry3 = (GenObj_sg2_c5_00097810_ptr2 *)(__INTPTR_TYPE__) (offset2 + offset4);
            gen_callee_e98b3e_00352364(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8));
            fvalue2 = (float) gen_callee_2af2bb_00362d54(gt_fpu_from_bits(entry3->f_10));
            fvalue2 = GenMulF(fvalue2, fvalue);
            fvalue3 = (float) gen_callee_1caea5_00362fbc(gt_fpu_from_bits(entry3->f_c), gt_fpu_from_bits(entry3->f_14));
            gen_callee_4cf612_0035206c(GenDivF(GenMulF(fvalue3, fvalue), 3.1415927f));
            if (frame.f_50 == 0)
            {
              gen_callee_f7337c_00352128(GenSubF(GenDivF(fvalue2, 3.1415927f), 90.0f));
              gen_callee_b4c3da_00351fb0(frame.f_94[(word2 * 4) + 2]);
              fvalue2 = gen_data_004defe8;
            }
            else
            {
              fvalue2 = gen_data_004defec;
            }
            fvalue2 = GenMulF(fvalue2, frame.f_94[(word2 * 4) + 1]);
            gen_callee_985e81_003522e0(fvalue2, fvalue2, fvalue2);
            entry4->f_1c = fvalue4;
            frame.f_98 = fvalue4;
            gen_callee_b34635_00350fb8(0x6d);
            gen_callee_1947bd_002f6170(GT_LOAD_P(GenObj_sg2_c5_00097810_tmp6, value->f_b88), *((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + offset)) + 0xb8c)), 0, 0);
            gen_callee_99b314_00354874(0x6d);
            gen_callee_68b778_00352940();
            offset2 = entry5->f_38;
          }
          offset3 = offset3 + 1;
          offset4 = offset4 + 0x18;
        }
        while (((s32) offset3) < offset2);
      }
      entry4->f_4 = 0;
      GT_STORE_P(frame.f_a0 , gen_tbl_004be260);
      gen_callee_0f60a1_002f46dc(&frame.f_a0);
    }
  }
  return;
}
