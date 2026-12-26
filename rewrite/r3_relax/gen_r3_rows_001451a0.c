/* GT PSP EBOOT 0x001451a0 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r3_rows_001451a0(float fvalue, GenObj_r3_rows_arg1_1e293f *value2)
{
  GenFrame_001451a0 frame;
  s16 word;
  s16 state;
  s32 limit;
  GenObj_r3_rows_001451a0_tmp *entry;
  GenObj_r3_rows_001451a0_tmp2 *entry2;
  GenObj_r3_rows_001451a0_tmp3 *entry3;
  u8 word2;
  s32 offset;
  GenObj_r3_rows_001451a0_tmp5 *entry4;
  void *handle;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue5 = 0.0f;
  entry = GT_LOAD_P(GenObj_r3_rows_001451a0_tmp, value2->f_c);
  entry4 = GT_LOAD_P(GenObj_r3_rows_001451a0_tmp5, value2->f_8);
  handle = ((void *) entry) + 0x170;
  fvalue2 = (float) gen_callee2_0015149c(value2);
  if (entry->f_26c == fvalue5)
  {
    entry4->f_584 = fvalue;
    entry4->f_736 = 0;
    entry4->f_59c = fvalue;
  }
  else
  {
    fvalue3 = (float) gen_callee_00148240(fvalue, handle, (s32) entry4->f_58e, (s32) entry4->f_58e, frame.f_30);
    word = entry4->f_58e;
    fvalue4 = entry4->f_584;
    entry4->f_59c = fvalue4;
    offset = 0;
    entry2 = handle;
    entry3 = (void *) entry4;
    do
    {
      offset = offset + 1;
      if ((entry2->f_e4 != fvalue5) && ((state = entry3->f_588 + ((s16) gt_fpu_trunc_w(gt_fpu_mul(fvalue2, gt_fpu_mul(gt_fpu_sub(gt_fpu_div(gt_fpu_mul(gt_fpu_cvt_s_w((s32) word), fvalue4), fvalue3), gt_fpu_cvt_s_w((s32) entry3->f_588)), entry2->f_ec)))), entry3->f_588 = state, state < 0)))
      {
        entry3->f_588_u16 = 0;
      }
      entry2 = ((void *) entry2) + 4;
      entry3 = ((void *) entry3) + 2;
    }
    while (offset != 2);
    fvalue2 = (float) gen_callee2_00148240(handle, (s32) entry4->f_588, (s32) entry4->f_58a, frame.f_30);
    fvalue2 = gt_fpu_mul(fvalue, fvalue2);
    fvalue5 = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry4->f_58e), 0.00024414062f), -0.25f), 0.5f);
    if (fvalue5 < 0.0625f)
    {
      fvalue5 = 0.0625f;
    }
    entry4->f_5a0 = 0;
    entry4->f_5a4 = gt_fpu_mul(gt_fpu_add(gt_fpu_add(fvalue2, gt_fpu_mul(fvalue5, gt_fpu_sub(1.0f, fvalue))), entry4->f_5a4), 0.5f);
    if (entry4->f_57b == '\0')
    {
      if (fvalue < 0.75f)
      {
        fvalue5 = gt_fpu_sub(entry4->f_584, 0.8f);
        if (fvalue5 < 0.0f)
        {
          fvalue5 = 0.0f;
        }
        entry4->f_5a0 = fvalue5;
        entry4->f_57b_u8 = 1;
      }
    }
    else
      if ((entry4->f_57b == '\x01') && (0.9f < fvalue))
    {
      entry4->f_57b_u8 = 0;
    }
    fvalue = 1.0f;
    entry4->f_584 = fvalue2;
    if (fvalue2 < fvalue3)
    {
      fvalue = gt_fpu_div(fvalue2, fvalue3);
    }
    entry4->f_58c_u16 = entry4->f_588_u16;
    if (((s32) ((u32) entry4->f_588_u16)) < ((s32) entry4->f_58a))
    {
      entry4->f_58c = entry4->f_58a;
    }
  }
  fvalue2 = (float) gen_callee_00145128(fvalue, value2);
  if (entry->f_26c <= 0.0f)
  {
    entry4->f_5a8 = fvalue2;
  }
  else
  {
    fvalue5 = gt_fpu_sub(entry4->f_59c, 0.75f);
    if ((fvalue5 <= 0.0f) || (fvalue2 <= 0.0f))
    {
      entry4->f_736 = 1;
    }
    else
    {
      if (fvalue2 < 588.0f)
      {
        fvalue5 = gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue5), 0.0017006802f);
      }
      limit = gt_fpu_trunc_w(gt_fpu_mul(gt_fpu_mul(fvalue5, fvalue5), 128.0f));
      word2 = 0x7f;
      if (limit < 0x80)
      {
        word2 = 1;
        if (0 < limit)
        {
          word2 = (s8) limit;
        }
      }
      entry4->f_736 = word2;
    }
    entry4->f_5a8 = fvalue2;
  }
  return fvalue2;
}


