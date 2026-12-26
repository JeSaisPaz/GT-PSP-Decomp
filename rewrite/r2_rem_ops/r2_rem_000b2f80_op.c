/* GT PSP EBOOT 0x000b2f80 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b2f80_op(u8 *value, s32 value2, GenObj_rem_arg2_0e669a *object3)
{
  u32 word;
  u32 word2;
  GenObj_rem_arg2_0e669a *entry;
  GenObj_rem_000b2f80_tmp3 *entry2;
  GenObj_rem_arg2_0e669a *entry3;
  u32 offset;
  u32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if ((-1) < value2)
  {
    entry2 = (void *)(value + 0xa4 + value2 * 0x48);
    offset2 = entry2->f_40;
    fvalue4 = object3->f_0;
    if (offset2 == 0)
    {
      fvalue6 = -3.4028235e+38f;
      fvalue5 = 3.4028235e+38f;
    }
    else
    {
      offset = 0;
      fvalue6 = -3.4028235e+38f;
      fvalue5 = 3.4028235e+38f;
      do
      {
        entry3 = (void *) (((void *) entry2) + (offset * 8));
        word2 = 0;
        word = offset2;
        if (offset != (offset2 - 1))
        {
          word2 = offset + 1;
          word = word2;
        }
        offset = word;
        entry = (void *) (((void *) entry2) + (word2 * 8));
        fvalue2 = entry3->f_4;
        fvalue3 = entry3->f_0;
        fvalue = -(entry->f_4 - fvalue2);
        if (fvalue != 0.0f)
        {
          fvalue2 = ((fvalue * (fvalue3 - fvalue4)) + ((entry->f_0 - fvalue3) * (fvalue2 - object3->f_4))) / fvalue;
          if (0.0f <= fvalue)
          {
            if (fvalue2 < fvalue5)
            {
              fvalue5 = fvalue2;
            }
          }
          else
            if (fvalue6 < fvalue2)
          {
            fvalue6 = fvalue2;
          }
        }
      }
      while (offset < offset2);
    }
    if (GenAbsF(fvalue5) < GenAbsF(fvalue6))
    {
      fvalue4 = (fvalue5 + fvalue4) + 0.01f;
    }
    else
    {
      fvalue4 = (fvalue4 + fvalue6) - 0.01f;
    }
    object3->f_0 = fvalue4;
  }
  return;
}
