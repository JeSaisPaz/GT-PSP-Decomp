/* GT PSP EBOOT 0x00152930 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00152930(GenObj_r3_rows_arg0_867d71 *value)
{
  u8 state;
  GenObj_r3_rows_00152930_tmp *entry;
  GenObj_r3_rows_00152930_tmp2 *entry2;
  u8 word;
  u8 *handle;
  float fvalue;
  float fvalue2;
  entry = gen_callee_00148cb8();
  if (entry == 0)
    goto label_1;
  entry = GT_LOAD_P(GenObj_r3_rows_00152930_tmp, value->f_8);
  handle = ((void *) entry) + 0x74b;
  if (entry->f_6c < 0.5f)
  {
    fvalue = entry->f_3c;
  }
  else
  {
    fvalue = gt_fpu_add(gt_fpu_add(gt_fpu_mul(entry->f_34, entry->f_64), gt_fpu_mul(entry->f_38, entry->f_68)), gt_fpu_mul(entry->f_6c, entry->f_3c));
  }
  word = *handle;
  if ((word & 2) == 0)
  {
    if (fvalue < 0.1f)
    {
      label_2:
      *handle = word | 6;

      gen_callee_001517cc(value, 0x78);
      word = *handle;
    }
    else
      if (fvalue < 0.15f)
    {
      fvalue2 = 0.0f;
      entry = 0;
      do
      {
        entry2 = gen_callee3_00151300(value, entry);
        entry = ((void *) entry) + 1;
        fvalue2 = gt_fpu_add(fvalue2, entry2->f_54);
      }
      while (entry != ((void *) 4));
      word = *handle;
      if (fvalue2 == 0.0f)
        goto label_2;
    }
  }
  state = word & 4;
  if ((word & 2) != 0)
  {
    if ((word & 4) == 0)
    {
      state = word & 4;
      if (0.15f <= fvalue)
        goto label_3;
      word = word | 4;
      *handle = word;
    }
    else
    {
      if (fvalue <= 0.5f)
        goto label_4;
      word = word ^ 4;
      *handle = word;
    }
    state = word & 4;
  }
  label_3:
  if (state == 0)
  {
    label_1:
    gen_callee_0015069c(value);

    gen_callee_0015cef0(value);
    gen_callee_00138968(value);
    return;
  }

  label_4:
  gen_callee_0013a0a4(value);

  return;
}

