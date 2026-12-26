/* GT PSP EBOOT 0x00142130 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_00142130(GenObj_r3_rows_arg0_37bf44 *value)
{
  GenFrame_00142130 frame;
  float *handle;
  float *handle2;
  u8 offset;
  GenObj_r3_rows_00142130_tmp *entry;
  GenObj_r3_rows_00142130_tmp2 *entry2;
  s32 *cursor;
  GenObj_r3_rows_00142130_fval3 *entry3;
  GenObj_r3_rows_00142130_tmp3 *entry4;
  s32 offset2;
  u32 result;
  GenObj_r3_rows_00142130_tmp6 *entry5;
  GenObj_r3_rows_00142130_ptr2 *entry6;
  u32 result2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  fvalue2 = 0.0f;
  cursor = frame.f_50;
  entry6 = (void *) frame.f_50;
  fvalue = 0.0f;
  entry5 = (void *) GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
  offset2 = 0;
  entry = ((void *) entry5) + 0x40;
  entry4 = (void *) entry5;
  do
  {
    entry3 = ((void *) entry4) + 0x6cc;
    handle = ((void *) entry) + 0xc;
    handle2 = ((void *) entry) + 0x18;
    offset2 = offset2 + 1;
    entry4 = ((void *) entry4) + 4;
    entry = ((void *) entry) + 4;
    fvalue = gt_fpu_add(fvalue, gt_fpu_mul(entry3->f_0, *handle));
    fvalue2 = gt_fpu_add(fvalue2, gt_fpu_mul(entry3->f_0, *handle2));
  }
  while (offset2 != 3);
  entry5->f_6c4 = fvalue;
  entry5->f_6c8 = fvalue2;
  fvalue = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_mul(fvalue, fvalue), gt_fpu_mul(fvalue2, fvalue2)));
  entry5->f_6dc = fvalue;
  if (fvalue < 0.2777778f)
  {
    entry5->f_6dc_u32 = 0;
    entry5->f_6d8 = entry5->f_704;
  }
  else
  {
    result2 = gt_fpu_bits(gen_callee_00346430(gt_fpu_neg(entry5->f_6cc), gt_fpu_from_bits(entry5->f_6d0)));
    entry5->f_6d8 = result2;
  }
  offset = entry5->f_74e;
  if (offset < 2)
  {
    if (offset == 0)
    {
      entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
      goto label_1;
    }
    if (entry5->f_6f8 <= (-1.5707964f))
    {
      entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
      goto label_1;
    }
    fvalue = 1.5707964f;
    if (1.5707964f <= entry5->f_6f8)
    {
      entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
      goto label_1;
    }
    if (entry5->f_6dc == 0.0f)
    {
      entry5->f_74e = 0;
    }
    else
    {
      fvalue2 = (float) gen_callee_0013860c(((void *) entry5) + 0x704, ((void *) entry5) + 0x6d8);
      if (fvalue2 < 0.0f)
      {
        fvalue2 = gt_fpu_neg(fvalue2);
      }
      if ((fvalue < fvalue2) && ((fvalue2 = gt_fpu_sub(3.1415927f, fvalue2), fvalue2 < 0.0f)))
      {
        fvalue2 = gt_fpu_neg(fvalue2);
      }
      if (0.17453292f <= fvalue2)
      {
        entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
        goto label_1;
      }
      entry5->f_74e = 0;
    }
  }
  else
  {
    entry5->f_74e = offset - 1;
  }
  entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
  label_1:
  entry = GT_LOAD_P(GenObj_r3_rows_00142130_tmp, value->f_c);

  offset2 = 0;
  fvalue = entry4->f_6f8;
  do
  {
    entry2 = gen_callee2_00151300(value, offset2);
    offset2 = offset2 + 1;
    entry2->f_2c = gt_fpu_sub(entry4->f_6c8, gt_fpu_mul(entry->f_40, fvalue));
    entry3 = (void *) (((void *) entry) + 0x30);
    entry = ((void *) entry) + 4;
    entry2->f_30 = gt_fpu_add(gt_fpu_mul(fvalue, entry3->f_0), entry4->f_6c4);
  }
  while (offset2 != 4);
  gen_callee_001465bc(value);
  entry5->f_714_u32 = entry5->f_6c4_u32;
  entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
  fvalue = entry4->f_714;
  if (0.0f <= fvalue)
  {
    fvalue2 = (float) gen_callee_0015149c(value);
    fvalue = gt_fpu_add(gt_fpu_mul(fvalue, fvalue2), entry4->f_724);
    entry4->f_724 = fvalue;
    if (8e+07f <= fvalue)
    {
      entry4->f_724 = gt_fpu_sub(fvalue, 8e+07f);
    }
    fvalue = entry5->f_714;
  }
  else
  {
    fvalue = entry5->f_714;
  }
  if (fvalue < 0.0f)
  {
    entry5->f_714 = gt_fpu_neg(fvalue);
  }
  gen_callee_00141db0(value);
  entry = GT_LOAD_P(GenObj_r3_rows_00142130_tmp, value->f_c);
  entry4 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp3, value->f_8);
  if ((((entry->f_270 != '\x03') || (entry4->f_53c == 0.0f)) || (entry4->f_6c4 <= (-0.2777778f))) || (0.2777778f <= entry4->f_6c4))
  {
    frame.f_50[0] = 0;
    while (cursor = cursor + 1, cursor != (frame.f_50 + 2))
    {
      *cursor = 0;
    }

    offset2 = 0;
    do
    {
      entry5 = gen_callee2_00151300(value, offset2);
      if (entry5->f_53 == '\0')
      {
        entry3 = gen_callee2_001514a8(value, offset2);
        entry5->f_34 = gt_fpu_sub(gt_fpu_mul(entry3->f_4, entry5->f_30), gt_fpu_mul(entry3->f_0, entry5->f_2c));
        frame.f_50[offset2 >> 1] = 1;
      }
      offset2 = offset2 + 1;
    }
    while (offset2 != 4);
    entry3 = (void *) (((void *) entry) + 800);
    offset2 = 0;
    fvalue = 0.5f;
    do
    {
      result = (offset2 << 1) ^ 1;
      if ((offset2 << 1) == 0x7e)
      {
        result = 0x7e;
      }
      entry5 = GT_LOAD_P(GenObj_r3_rows_00142130_tmp6, entry6->f_0);
      entry2 = (void *) ((offset2 + (void *) entry) + 0x270);
      offset2 = offset2 + 1;
      entry6 = ((void *) entry6) + 4;
      if ((entry5 != 0) || ((*(u8 *) (void *) &entry2->f_14) == '\0'))
      {
        entry5 = gen_callee2_00151300(value, (offset2 - 1) << 1);
        fvalue3 = entry5->f_34;
        entry5 = gen_callee2_00151300(value, result);
        fvalue2 = entry3->f_0;
        if (entry->f_274 != '\0')
        {
          fvalue2 = *((float *) ((((((u32) entry->f_272) * 4) + (void *) entry) + 0x270) + 0xb0));
        }
        entry4->f_5fc = gt_fpu_mul(gt_fpu_mul(fvalue2, gt_fpu_add(fvalue3, entry5->f_34)), fvalue);
      }
      entry3 = ((void *) entry3) + 4;
      entry4 = ((void *) entry4) + 4;
    }
    while (offset2 != 2);
  }
  return;
}

