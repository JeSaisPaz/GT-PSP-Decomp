/* GT PSP EBOOT 0x0015b194 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r3_rows_0015b194(GenObj_r3_rows_arg0_f58345 *value, s32 value2, GenObj_r3_rows_arg2_c76783 *object3, float *object4)
{
  GenObj_r3_rows_0015b194_tmp2 *entry;
  GenObj_r3_rows_0015b194_tmp2 *entry2;
  u32 offset;
  s32 idx;
  GenObj_r3_rows_0015b194_tmp4 *entry3;
  float fvalue;
  float fvalue2;
  entry3 = GT_LOAD_P(GenObj_r3_rows_0015b194_tmp4, value->f_8);
  offset = (u32) (s32) entry3->f_67a;
  if (offset == 0x14)
  {
    idx = ((u32) entry3->f_678) - value2;
    if (idx < 0)
    {
      idx = idx + 5;
    }
    entry3 = ((void *) (((void *) entry3) + (idx * 0xc))) + 0x610;
    object3->f_0 = entry3->f_8;
    idx = (4 - value2) * 0x14;
    fvalue = entry3->f_c;
  }
  else
  {
    if (value2 == 0)
    {
      gen_callee_0015b174(value, object3);
      fvalue2 = 80.0f;
      *object4 = gt_fpu_div(gt_fpu_cvt_s_w((s32) (0x14 - ((u32) (s32) entry3->f_67a))), 60.0f);
      goto label_1;
    }
    if (4 < value2)
    {
      value2 = ((u32) entry3->f_678) - value2;
      idx = value2 + 2;
      fvalue = gt_fpu_div((float) offset, 20.0f);
      if (idx < 0)
      {
        idx = value2 + 7;
      }
      entry2 = ((void *) (((void *) entry3) + (idx * 0xc))) + 0x610;
      entry = ((void *) (((void *) entry3) + (((u32) entry3->f_679) * 0xc))) + 0x610;
      fvalue2 = 0.0f;
      object3->f_0 = gt_fpu_add(entry2->f_8, gt_fpu_mul(fvalue, gt_fpu_sub(entry->f_8, entry2->f_8)));
      object3->f_4 = gt_fpu_add(entry2->f_c, gt_fpu_mul(fvalue, gt_fpu_sub(entry->f_c, entry2->f_c)));
      object3->f_8 = gt_fpu_add(entry2->f_10, gt_fpu_mul(fvalue, gt_fpu_sub(entry->f_10, entry2->f_10)));
      *object4 = gt_fpu_div((float) entry3->f_67a, 60.0f);
      goto label_1;
    }
    idx = ((u32) entry3->f_678) - value2;
    idx = idx + 1;
    if (idx < 0)
    {
      idx = idx + 5;
    }
    entry3 = ((void *) (((void *) entry3) + (idx * 0xc))) + 0x610;
    object3->f_0 = entry3->f_8;
    idx = ((4 - value2) * 0x14) + offset;
    fvalue = entry3->f_c;
  }
  object3->f_4 = fvalue;
  fvalue2 = gt_fpu_cvt_s_w(idx);
  object3->f_8 = entry3->f_10;
  *object4 = 0.33333334f;
  label_1:
  return gt_fpu_div(fvalue2, 80.0f);

}


