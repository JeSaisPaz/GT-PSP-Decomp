/* GT PSP EBOOT 0x002e1ff8 - leaf helper */
#include "g2m_b11.h"
void fn_sgxseq_002e1ff8(u32 value, Arg1Object_9c5701 *value2, s32 value3)
{
  s32 state;
  u32 result;
  u8 status;
  u32 word;
  s32 offset;
  if (value2->s32_40 == value2->s32_48)
  {
    word = 0;
    do
    {
      result = GT_LOAD_FN(Vcall_002e1ff8_1, value2->ptr_34)(value2);
      word = (word << 7) | (result & 0x7f);
    }
    while ((result & 0x80) != 0);
    if (((s32) word) < 1)
    {
      status = value2->u8_55;
      goto label_1;
    }
    value2->s32_4c = value2->s32_4c + gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w((s32) word), value2->f32_50));
  }
  status = value2->u8_55;
  label_1:
  offset = 0;

  while ((status == '\0') && (value2->s32_4c < 1))
  {
    state = GT_LOAD_FN(Vcall_002e1ff8_2, value2->ptr_38)(value2);
    if (state < 1)
      break;
    if (0x3fff < offset)
      goto label_2;
    state = fn_sgxseq_002e1d60(value, value2, 1);
    if (state == 0)
    {
      return;
    }
    status = value2->u8_55;
    if (status == '\0')
    {
      word = 0;
      do
      {
        result = GT_LOAD_FN(Vcall_002e1ff8_1, value2->ptr_34)(value2);
        word = (word << 7) | (result & 0x7f);
      }
      while ((result & 0x80) != 0);
      status = value2->u8_55;
      if (0 < ((s32) word))
      {
        value2->s32_4c = value2->s32_4c + gt_fpu_trunc_w(GenMulF(gt_fpu_cvt_s_w((s32) word), value2->f32_50));
      }
      offset = offset + 1;
    }
    else
    {
      offset = offset + 1;
    }
  }

  if (offset < 0x4000)
  {
    offset = GT_LOAD_FN(Vcall_002e1ff8_2, value2->ptr_38)(value2);
    if (0 < offset)
    {
      value2->s32_4c = value2->s32_4c - value3;
      return;
    }
  }
  else
  {
    label_2:
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x9d4, gen_str_0048d6d8);
    }

  }
  value2->u8_55 = 1;
  return;
}
