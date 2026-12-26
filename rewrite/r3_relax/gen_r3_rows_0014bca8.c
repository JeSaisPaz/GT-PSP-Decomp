/* GT PSP EBOOT 0x0014bca8 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0014bca8(GenObj_r3_rows_arg0_f61924 *object)
{
  GenFrame_0014bca8 frame;
  u8 word;
  GenObj_r3_rows_0014bca8_tmp *entry;
  s32 res;
  GenObj_r3_rows_0014bca8_ptr *entry2;
  GenObj_r3_rows_0014bca8_ptr2 *entry3;
  float fvalue;
  float fvalue2;
  entry3 = GT_LOAD_P(GenObj_r3_rows_0014bca8_ptr2, object->f_8);
  entry2 = GT_LOAD_P(GenObj_r3_rows_0014bca8_ptr, GT_LOAD_P(GenObj_r3_rows_0014bca8_tmp, object->f_0)->f_10);
  if (entry2 == 0)
  {
    word = entry3->f_7;
  }
  else
  {
    res = GT_LOAD_FN(GenVfn_0014bca8_1, GT_LOAD_P(GenVt_0014bca8_ptr, entry2->f_0)->f_20)(entry2, entry3->f_0);
    if (res < 1)
    {
      word = entry3->f_7;
    }
    else
    {
      fvalue = (float) gen_callee_0014b514(gt_fpu_mul(gt_fpu_cvt_s_w(res), 0.2777778f), object, frame.f_20);
      if (entry3->f_534 <= fvalue)
      {
        word = entry3->f_7;
      }
      else
      {
        if ((entry3->f_510 == '\0') != (entry3->f_5f8 == '\0'))
        {
          entry3->f_534 = fvalue;
        }
        word = entry3->f_7;
      }
    }
  }
  if ((((word & 2) != 0) && (((s8) entry3->f_3) == '\0')) && (entry3->f_e == '\0'))
  {
    fvalue = (float) gen_callee2_0014b514(GenBitsF32(entry3->f_6c4), object);
    entry = GT_LOAD_P(GenObj_r3_rows_0014bca8_tmp, object->f_0);
    fvalue2 = gt_fpu_add(gt_fpu_sub(entry->f_3a8, gt_fpu_mul(entry->f_3b0, entry3->f_538)), gt_fpu_mul(entry->f_3ac, gt_fpu_mul(entry3->f_6c0, entry3->f_6c0)));
    if (fvalue2 <= 1.0f)
    {
      if (fvalue2 < 0.0f)
      {
        fvalue2 = 0.0f;
      }
    }
    else
    {
      fvalue2 = 1.0f;
    }
    if (entry3->f_530 < gt_fpu_mul(fvalue2, fvalue))
    {
      entry3->f_534 = gt_fpu_mul(fvalue2, fvalue);
    }
  }
  return;
}


