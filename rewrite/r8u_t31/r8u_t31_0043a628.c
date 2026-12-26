/* GT PSP EBOOT 0x0043a628 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a628(s32 value, s32 value2, s32 value3, GenObj_t31_arg3_aa8212 *object4)
{
  GenObj_t31_0043a628_ptr *entry;
  s32 word;
  GenObj_t31_0043a628_ptr *entry2;
  float fvalue;
  u32 word2;
  s32 offset;
  u32 word3;
  float fvalue2;
  word3 = object4->f_0;
  offset = (value2 + (-1)) / 2;
  fvalue2 = (float) object4->f_4;
  if (value3 < value2)
  {
    entry = (GenObj_t31_0043a628_ptr *) R8U_P(R8U_P((offset * 8) + value));
    if (fvalue2 <= ((float) entry->f_4))
    {
      value2 = value2 << 3;
    }
    else
    {
      fvalue = entry->f_4;
      while (1)
      {
        word2 = entry->f_0;
        word = (offset + (-1)) / 2;
        entry2 = (void *) ((GenObj_t31_0043a628_ptr *) R8U_P(R8U_P((value2 * 8) + value)));
        entry2->f_4 = fvalue;
        entry = (GenObj_t31_0043a628_ptr *) R8U_P(R8U_P((word * 8) + value));
        entry2->f_0 = word2;
        if (offset <= value3)
          break;
        if (fvalue2 <= ((float) entry->f_4))
        {
          value2 = offset << 3;
          goto label_1;
        }
        fvalue = entry->f_4;
        offset = word;
        value2 = offset;
      }

      value2 = offset << 3;
    }
  }
  else
  {
    value2 = value2 << 3;
  }
  label_1:
  ((u32 *) R8U_P(R8U_P(value2 + value)))[1] = gt_fpu_bits(fvalue2);

  *((u32 *) R8U_P(R8U_P(value2 + value))) = word3;
  return;
}
