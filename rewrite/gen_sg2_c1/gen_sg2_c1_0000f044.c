/* GT PSP EBOOT 0x0000f044 - leaf helper */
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

void gen_sg2_c1_0000f044(GenObj_sg2_c1_arg0_763087 *value, u8 *value2)
{
  GenObj_sg2_c1_0000f044_ptr *entry;
  GenObj_sg2_c1_0000f044_tmp *entry2;
  u32 *handle;
  void *handle2;
  GenObj_sg2_c1_0000f044_ptr3 *entry3;
  u32 state;
  GenObj_sg2_c1_0000f044_tmp4 *entry4;
  GenObj_sg2_c1_0000f044_ptr4 *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  u32 word;
  entry4 = GT_LOAD_P(GenObj_sg2_c1_0000f044_tmp4, value->f_a8);
  if (entry4 != 0)
  {
    entry2 = gen_callee_882db4_001d9c94(entry4);
    entry5 = (void *) (((void *) value) + 0x220);
    if (entry2 != ((void *) 0x10))
    {
      entry4->f_e8 = 6;
      fvalue3 = 0.0f;
      gen_callee_10835e_001da054(entry4, 0x10);
      gen_callee_f72089_001da1bc(entry4, 0x10);
      entry2 = (GenObj_sg2_c1_0000f044_tmp *) ((s32) 0xe);
      fvalue2 = 1.0f;
      do
      {
        fvalue = (float) gen_callee_501308_0000a024(fvalue3, 0.0f, entry5, entry4, entry2, 0x30);
        entry2 = ((void *) entry2) + (-2);
        fvalue3 = GenAddF(fvalue3, GenAddF(fvalue, fvalue2));
      }
      while ((entry2 != (void *)(__INTPTR_TYPE__)(-2)));
    }
    entry2 = gen_callee_94dd93_0008f684(GT_LOAD_P(GenObj_sg2_c1_0000f044_tmp, value->f_4), 0);
    handle2 = 0;
    handle = (void *) (((void *) value) + 0x280);
    do
    {
      entry = (void *) (value2 + 0x558);
      handle2 = (void *) (((u8 *) handle2) + 1);
      value2 = value2 + 2;
      if ((s32)(__INTPTR_TYPE__) entry2 == *((s16 *) entry))
      {
        state = *handle;
        goto label_1;
      }
      handle = (u32 *) (((u8 *) handle) + 4);
    }
    while (handle2 != ((void *) 4));
    state = 0;
    label_1:
    if (state != value->f_27c)
    {
      entry2 = (GenObj_sg2_c1_0000f044_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_c1_0000f044_ptr3, entry5->f_0)) + ((((s32) (state % 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000f044_ptr3, entry5->f_0)->f_8) + (-1))) * 0x10)));
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_300), gt_fpu_from_bits(entry2->f_304), gt_fpu_from_bits(entry2->f_308), gt_fpu_from_bits(entry2->f_30c), entry4, 0);
      word = (u32) ((((u64) state) * 0xcccccccd) >> 0x20);
      entry2 = (GenObj_sg2_c1_0000f044_tmp *) 2;
      do
      {
        handle2 = ((void *) entry2) + 2;
        entry3 = (void *) gen_arru32_004de9f0;
        state = word >> 3;
        if (state != 0)
        {
          entry3 = (void *) (((u8 *) ((GenObj_sg2_c1_GenObjNest_0000f044_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c1_0000f044_ptr3, entry5->f_0)) + (((GenSrem(state, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000f044_ptr3, entry5->f_0)->f_8) + (-1))) * 0x10))))) + 0x300);
        }
        gen_callee_120544_001d7078(gt_fpu_from_bits(entry3->f_0), gt_fpu_from_bits(entry3->f_4), gt_fpu_from_bits(entry3->f_8_u32), gt_fpu_from_bits(entry3->f_c), entry4, entry2);
        word = (u32) ((((u64) state) * 0xcccccccd) >> 0x20);
        entry2 = handle2;
      }
      while (handle2 != ((void *) 0x10));
    }

    value->f_27c = state;
  }
  return;
}
