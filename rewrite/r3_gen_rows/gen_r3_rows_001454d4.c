/* GT PSP EBOOT 0x001454d4 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_001454d4(GenObj_r3_rows_arg0_ba6718 *value, s32 value2, GenObj_r3_rows_arg2_2981da *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_001454d4 frame;
  u8 word;
  u8 word2;
  u8 word3;
  u8 word4;
  s32 index;
  u16 *cursor;
  u32 offset;
  u32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  if ((((u32) value4) & 0xffu) != 0u)
  {
    value->f_156 = 0;
  }
  gen_callee_0014d5c4(value, &frame.f_30, &frame.f_2f, &frame.f_2e, &frame.f_2d, frame.f_20, frame.f_1c);
  gen_callee_0014d4a4(value, frame.f_2e, &frame.f_2c, frame.f_28, frame.f_24);
  offset2 = (u32) value->f_155;
  index = 0;
  if (4 < ((s32) offset2))
  {
    index = 2;
    if (((s32) offset2) < 8)
    {
      index = offset2 - 5;
    }
  }
  index = index * 6;
  fvalue4 = gt_fpu_div((float) (value2 + (-0x96)), 250.0f);
  fvalue3 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) value->f_150), 0.001f);
  if (value->f_154 == '\x01')
  {
    fvalue3 = gt_fpu_mul(fvalue3, gt_fpu_mul(gt_fpu_cvt_s_w((s32) value->f_152), 0.001f));
  }
  word = gen_arru8_004da074[index];
  word2 = gen_arru8_004da073[index];
  word3 = gen_arru8_004da072[index];
  word4 = gen_arru8_004da075[index];
  fvalue2 = gt_fpu_add(gt_fpu_div(200.0f, (float) ((u8) gen_arru8_004da071[index])), gt_fpu_mul(fvalue4, gt_fpu_sub(gt_fpu_div(200.0f, (float) ((u8) gen_arru8_004da070[index])), gt_fpu_div(200.0f, (float) ((u8) gen_arru8_004da071[index])))));
  fvalue3 = gt_fpu_div(gt_fpu_div(gt_fpu_mul(gt_fpu_mul((float) (((u32) value->f_bd) * 100), 0.10471976f), frame.f_2c), gt_fpu_mul(gt_fpu_cvt_s_w(value2), 0.2777778f)), fvalue3);
  if (offset2 != 0)
  {
    cursor = ((void *) object3) + (offset2 * 2);
    offset = 0;
    do
    {
      index = offset2 - offset;
      offset = offset + 1;
      if (index == 1)
      {
        fvalue3 = gt_fpu_mul(fvalue3, gt_fpu_add(gt_fpu_div(200.0f, (float) word4), gt_fpu_mul(fvalue4, gt_fpu_sub(gt_fpu_div(200.0f, (float) word), gt_fpu_div(200.0f, (float) word4)))));
      }
      fvalue = gt_fpu_mul(fvalue3, 1000.0f);
      fvalue3 = gt_fpu_mul(fvalue3, fvalue2);
      fvalue2 = gt_fpu_mul(fvalue2, gt_fpu_add(gt_fpu_div(200.0f, (float) word2), gt_fpu_mul(fvalue4, gt_fpu_sub(gt_fpu_div(200.0f, (float) word3), gt_fpu_div(200.0f, (float) word2)))));
      *cursor = (s16) gt_fpu_trunc_w(fvalue);
      cursor = cursor + (-1);
    }
    while (offset2 != offset);
  }
  index = (((s16) object3->f_2) * 3) + ((s32) ((s16) object3->f_4));
  if (index < 0)
  {
    index = index + 3;
  }
  object3->f_0 = (s16) (index >> 2);
  return;
}


