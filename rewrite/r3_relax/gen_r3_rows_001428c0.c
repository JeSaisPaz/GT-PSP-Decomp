/* GT PSP EBOOT 0x001428c0 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r3_rows_001428c0(float fvalue, GenObj_r3_rows_arg1_f2ae25 *object2)
{
  float *table = (float *) ((void *) GT_LOAD_P(GenObj_r3_rows_GenObjNest_001428c0_1, object2->f_8));
  float *cursor3 = GT_LOAD_P(void, object2->f_4);
  float *cursor2;
  s32 byte_off = 0;
  u32 index = ((s32) object2->f_0) - 1;
  u32 offset;
  u32 index2 = 0;
  u32 word;
  float fvalue2;
  float fvalue3;
  if (fvalue <= cursor3[0])
  {
    return table[0];
  }
  if (cursor3[(s32) index] <= fvalue)
  {
    return table[(s32) index];
  }
  offset = index;
  if (3 < index)
  {
    word = index2;
    do
    {
      index2 = index >> 1;
      if (cursor3[index2] <= fvalue)
      {
        if (fvalue == cursor3[index2])
          return table[index2];
      }
      else
      {
        offset = index2;
        index2 = word;
      }
      index = index2 + offset;
      word = index2;
    }
    while (3 < (offset - index2));
    byte_off = index2 * 4;
  }
  cursor2 = (float *) ((void *) (((u8 *) cursor3) + byte_off));
  if (index2 < offset)
  {
    fvalue3 = *cursor2;
    if (fvalue3 <= fvalue)
    {
      byte_off = index2 * 4;
      cursor2 = (float *) ((void *) (((u8 *) cursor3) + byte_off));
      do
      {
        cursor2 = cursor2 + 1;
        byte_off = byte_off + 4;
        index2 = index2 + 1;
        if (index2 == offset)
        {
          byte_off = index2 * 4;
          cursor2 = (float *) ((void *) (((u8 *) cursor3) + byte_off));
          fvalue3 = *cursor2;
          goto label_2;
        }
        fvalue3 = *cursor2;
      }
      while (fvalue3 <= fvalue);
      cursor2 = (float *) ((void *) (((u8 *) cursor3) + byte_off));
    }
  }
  else
  {
    fvalue3 = *cursor2;
  }
  label_2:
  fvalue2 = *((float *) ((void *) ((((u8 *) table) + byte_off) - 4)));

  return gt_fpu_add(fvalue2, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(*((float *) ((void *) (((u8 *) table) + byte_off))), fvalue2), gt_fpu_sub(fvalue, cursor2[-1])), gt_fpu_sub(fvalue3, cursor2[-1])));
}

