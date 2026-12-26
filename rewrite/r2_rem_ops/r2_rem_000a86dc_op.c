/* GT PSP EBOOT 0x000a86dc - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r2_rem_000a86dc_op(GenObj_rem_arg0_a0f99d *value, GenObj_rem_arg1_58b375 *value2)
{
  void *handle;
  s32 touching;
  GenObj_rem_000a86dc_tmp6 *entry;
  GenObj_rem_000a86dc_tmp6 *entry2;
  s32 offset;
  u8 word;
  GenObj_rem_000a86dc_tmp6 *entry3;
  s32 offset2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  float fvalue13;
  float fvalue14;
  float fvalue15;
  float fvalue16;
  float fvalue17;
  touching = 0;
  if (GenAbsF(value->f_10 - value2->f_10) <= 4.0f)
  {
    fvalue9 = value2->f_8 - value->f_8;
    fvalue6 = value2->f_c - value->f_c;
    if (GenSqrtF((fvalue9 * fvalue9) + (fvalue6 * fvalue6)) <= (value->f_3c4 + value2->f_3c4))
    {
      entry3 = ((void *) value2) + 0x64;
      offset2 = 8;
      fvalue14 = 0.0f;
      fvalue15 = 0.0f;
      fvalue16 = 0.0f;
      do
      {
        fvalue11 = 0.0f;
        fvalue12 = 0.0f;
        fvalue13 = 0.0f;
        word = 0;
        offset = 0;
        handle = ((void *) value) + 0x64;
        entry2 = ((void *) value) + 0x240;
        do
        {
          entry = handle;
          fvalue5 = entry3->f_14 - entry2->f_14;
          fvalue7 = entry3->f_10 - entry2->f_10;
          fvalue10 = entry->f_10 - entry2->f_10;
          fvalue8 = entry->f_14 - entry2->f_14;
          fvalue4 = (fvalue9 * fvalue5) - (fvalue6 * fvalue7);
          fvalue2 = fvalue14;
          fvalue3 = fvalue15;
          fvalue17 = fvalue16;
          if (((fvalue10 * fvalue5) - (fvalue8 * fvalue7)) < 0.0f)
            goto label_1;
          if (!word)
          {
            if (0.0f <= fvalue4)
            {
              word = 1;
              fvalue17 = 0.0f;
              fvalue3 = (fvalue9 * (entry3->f_14 - entry->f_14)) - (fvalue6 * (entry3->f_10 - entry->f_10));
              fvalue2 = fvalue4 - fvalue3;
              if (fvalue3 <= 0.0f)
              {
                if (fvalue2 != 0.0f)
                {
                  fvalue17 = fvalue4 / fvalue2;
                }
                fvalue11 = (fvalue17 * fvalue8) - fvalue5;
                fvalue12 = (fvalue17 * fvalue10) - fvalue7;
                fvalue13 = (fvalue9 * fvalue12) + (fvalue6 * fvalue11);
                goto label_2;
              }
            }
            word = 0;
          }
          label_2:
          offset = offset + 1;

          handle = ((void *) entry) + 0x44;
          entry2 = entry;
        }
        while (offset != 8);
        fvalue2 = fvalue12;
        fvalue3 = fvalue13;
        fvalue17 = fvalue11;
        if (fvalue13 <= fvalue15)
        {
          fvalue2 = fvalue14;
          fvalue3 = fvalue15;
          fvalue17 = fvalue16;
        }
        label_1:
        offset2 = offset2 + (-1);

        entry3 = ((void *) entry3) + 0x44;
        fvalue14 = fvalue2;
        fvalue15 = fvalue3;
        fvalue16 = fvalue17;
      }
      while (offset2 != 0);
      if (0.0f < fvalue3)
      {
        fvalue17 = fvalue17 * 0.5f;
        gen_callee_000a866c(fvalue2 * 0.5f, fvalue17, value2);
        gen_callee2_000a866c((-(fvalue2 * 0.5f)), (-fvalue17), value);
        touching = 1;
      }
    }
  }
  return touching;
}
