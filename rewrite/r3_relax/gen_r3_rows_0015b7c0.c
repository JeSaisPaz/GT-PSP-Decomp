/* GT PSP EBOOT 0x0015b7c0 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0015b7c0(GenObj_r3_rows_arg0_52e45d *value)
{
  GenFrame_0015b7c0 frame;
  GenObj_r3_rows_0015b7c0_tmp *entry;
  GenObj_r3_rows_0015b7c0_tmp *entryB;
  GenObj_r3_rows_0015b7c0_tmp *entryC;
  GenObj_r3_rows_0015b7c0_tmp2 *entry2;
  GenObj_r3_rows_0015b7c0_tmp8 *objA;
  GenObj_r3_rows_0015b7c0_tmp8 *objB;
  void *seen;
  s32 count;
  s32 i;
  s32 k;
  float fvalue;
  count = value->f_8;
  if (0 < count)
  {
    i = 0;
    do
    {
      entry = gen_callee_p_00148f40(value, i);
      if (GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entry->f_8) != 0)
      {
        entry2 = gen_callee_p_00148fb8(value, i);
        entry2->f_67c_u32 = 0;
      }
      i = i + 1;
    }
    while (i != count);
  }
  entry2 = gen_callee_00149040(value);
  if ((entry2 != 0) && (0 < count))
  {
    i = 0;
    do
    {
      entry = gen_callee_p_00148f40(value, i);
      if (GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entry->f_8) != 0)
      {
        entryB = gen_callee_p_00148ff8(value, i);
        k = i + 1;
        if (k < count)
        {
          do
          {
            entryC = gen_callee_p_00148f40(value, k);
            if (GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entryC->f_8) != 0)
            {
              entryC = gen_callee_p_00148ff8(value, k);
              objA = GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entryB->f_8);
              objB = GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entryC->f_8);
              seen = gen_callee_00151774(entryB);
              if (((seen == 0) && ((seen = gen_callee_00151774(entryC), seen == 0))) && ((objA->f_c & 0x10) == (objB->f_c & 0x10)))
              {
                frame.f_40[0] = gt_fpu_sub(objB->f_10, objA->f_10);
                frame.f_40[1] = gt_fpu_sub(objB->f_14, objA->f_14);
                frame.f_40[2] = gt_fpu_sub(objB->f_18, objA->f_18);
                fvalue = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_add(gt_fpu_mul(frame.f_40[0], frame.f_40[0]), gt_fpu_mul(frame.f_40[1], frame.f_40[1])), gt_fpu_mul(frame.f_40[2], frame.f_40[2])));
                if (fvalue <= 200.0f)
                {
                  if (objA->f_3 != '\x04')
                  {
                    gen_callee_0015b4ec(entryB, entryC);
                  }
                  if (objB->f_3 != '\x04')
                  {
                    gen_callee_0015b4ec(entryC, entryB);
                  }
                }
              }
            }
            k = k + 1;
          }
          while (k != count);
        }
      }
      i = i + 1;
    }
    while (i < count);
    i = 0;
    do
    {
      entry = gen_callee_p_00148f40(value, i);
      k = i + 1;
      if (GT_LOAD_P(GenObj_r3_rows_0015b7c0_tmp8, entry->f_8) != 0)
      {
        entry2 = gen_callee_p_00148fb8(value, i);
        if (1.0f < entry2->f_67c)
        {
          entry2->f_67c_u32 = 0x3f800000;
        }
      }
      i = k;
    }
    while (count != k);
  }
  return;
}

