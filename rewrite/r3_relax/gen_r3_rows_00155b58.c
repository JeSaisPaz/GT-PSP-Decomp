/* GT PSP EBOOT 0x00155b58 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00155b58(GenObj_r3_rows_arg0_d817c4 *object)
{
  u8 result;
  GenObj_r3_rows_00155b58_tmp2 *entry;
  s32 offset2;
  float *handle;
  float *handle2;
  GenObj_r3_rows_00155b58_ptr *entry2;
  void *base;
  s32 idx;
  float fvalue;
  offset2 = 0;
  entry2 = GT_LOAD_P(GenObj_r3_rows_00155b58_ptr, object->f_8);
  result = entry2->f_0;
  label_1:
  fvalue = (float) gen_callee_001524e4(object);

  handle2 = gen_arrfloat_004ef570 + offset2;
  handle = gen_arrfloat_004ef588 + offset2;
  do
  {
    idx = offset2 * 4;
    offset2 = offset2 + 1;
    base = gen_callee_v_00155180(object->f_0, result);
    entry = (void *) (((u8 *) base) + idx);
    fvalue = gt_fpu_add(entry->f_8c, gt_fpu_mul(gt_fpu_sub(gt_fpu_mul(*handle2, gt_fpu_sub(fvalue, entry->f_7c)), gt_fpu_mul(*handle, entry->f_8c)), 0.016683333f));
    entry->f_8c = fvalue;
    entry->f_7c = gt_fpu_add(entry->f_7c, gt_fpu_mul(fvalue, 0.016683333f));
    if (2 < offset2)
    {
      return;
    }
    if (offset2 == 1)
    {
      fvalue = (float) gen_callee_001524d8(object);
    }
    else
    {
      fvalue = 0.0f;
      if (offset2 == 2)
      {
        fvalue = entry2->f_6e0;
      }
      else
        if (offset2 == 0)
        goto label_1;
    }
    handle2 = handle2 + 1;
    handle = handle + 1;
  }
  while (1);
}

