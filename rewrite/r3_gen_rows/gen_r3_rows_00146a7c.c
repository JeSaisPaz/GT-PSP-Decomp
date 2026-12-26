/* GT PSP EBOOT 0x00146a7c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00146a7c(GenObj_r3_rows_arg0_9cb4d6 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  u8 word;
  u8 word2;
  u8 word3;
  u8 word4;
  GenObj_r3_rows_00146a7c_tmp *entry;
  s32 offset;
  GenObj_r3_rows_00146a7c_tmp3 *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry2 = GT_LOAD_P(GenObj_r3_rows_00146a7c_tmp3, value->f_8);
  fvalue2 = (float) gen_callee2_0015149c(value);
  if ((((u32) value2) & 0xffu) != 0u)
  {
    entry2->f_f = 0;
    return;
  }
  if (entry2->f_d == '\0')
  {
    if ((entry2->f_e == '\0') && ((word3 = 0, entry2->f_3 != '\x02')))
    {
      word4 = 0;
      if ((entry2->f_6c4 <= (-0.2777778f)) || (0.2777778f <= entry2->f_6c4))
        goto label_1;
      fvalue = 0.0f;
      offset = 0;
      do
      {
        entry = gen_callee2_00151300(value, offset);
        offset = offset + 1;
        if (entry->f_70 != fvalue)
        {
          word = 0;
          goto label_2;
        }
      }
      while (offset != 4);
      word = 1;
      label_2:
      word2 = 1;

      if ((entry2->f_538 <= 0.0f) && ((word2 = 0, 0.0f < entry2->f_53c)))
      {
        word2 = 1;
      }
      word3 = 0;
      if (word)
      {
        if (!word2)
        {
          word4 = 0;
          goto label_1;
        }
        goto label_3;
      }
    }
    word3 = 0;
    word4 = 0;
  }
  else
  {
    label_3:
    word3 = 1;

    word4 = 1;
  }
  label_1:
  entry2->f_f = word4;

  if (word3)
  {
    entry2->f_6c8 = 0;
    entry2->f_6f8 = 0;
    entry2->f_6cc_u32 = 0;
    entry2->f_6d0 = 0;
    entry2->f_6a4 = 0;
    entry2->f_6b4_u32 = 0;
    entry2->f_6b8_u32 = 0;
    entry2->f_6c0 = 0;
    entry2->f_6c4_u32 = 0;
  }
  else
  {
    fvalue3 = entry2->f_6b4;
    fvalue = entry2->f_6b8;
    offset = 0;
    do
    {
      offset = offset + 1;
      entry2->f_6cc = gt_fpu_add(entry2->f_6cc, gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue3), entry2->f_1c), gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue), entry2->f_28)));
      entry2 = ((void *) entry2) + 4;
    }
    while (offset != 2);
  }
  return;
}

