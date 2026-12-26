/* GT PSP EBOOT 0x00137e1c - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r3_rows_00137e1c(GenObj_r3_rows_arg0_01e741 *value, GenObj_r3_rows_arg1_5741cb *value2)
{
  s8 state;
  u8 handle;
  GenObj_r3_rows_00137e1c_tmp *entry;
  s32 handle2;
  s32 count;
  GenObj_r3_rows_00137e1c_tmp3 *entry2;
  GenObj_r3_rows_00137e1c_tmp4 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  fvalue5 = 0.0f;
  count = 0;
  handle2 = 0;
  fvalue6 = 0.0f;
  fvalue8 = 0.0f;
  fvalue3 = 0.0f;
  entry2 = GT_LOAD_P(GenObj_r3_rows_00137e1c_tmp3, value->f_8);
  do
  {
    entry = gen_callee3_00151300(value, handle2);
    handle = handle2 < 2;
    handle2 = handle2 + 1;
    if (handle && (entry->f_54 != fvalue6))
    {
      fvalue3 = gt_fpu_add(fvalue3, entry->f_8c);
      fvalue5 = gt_fpu_add(fvalue5, entry->f_88);
      count = count + 1;
      fvalue8 = gt_fpu_add(fvalue8, gt_fpu_mul(entry->f_3c, entry->f_3c));
    }
  }
  while (handle2 != 4);
  if (count != 0)
  {
    fvalue5 = gt_fpu_mul(fvalue5, gt_fpu_add(gt_fpu_div(fvalue8, gt_fpu_cvt_s_w(count)), 0.1f));
  }
  if (fvalue5 < 0.0f)
  {
    fvalue5 = gt_fpu_neg(fvalue5);
  }
  fvalue5 = gt_fpu_mul(fvalue5, 0.00065039063f);
  if (0.333f < fvalue5)
  {
    fvalue5 = 0.333f;
  }
  fvalue3 = gt_fpu_mul(fvalue3, 5.1020408e-05f);
  fvalue3 = gt_fpu_mul(fvalue3, fvalue3);
  if (0.333f < fvalue3)
  {
    fvalue3 = 0.333f;
  }
  fvalue6 = 0.0f;
  handle2 = 0;
  do
  {
    entry3 = gen_callee3_00151300(value, handle2);
    if (entry3->f_10c == '\0')
    {
      fvalue8 = (float) gen_callee_i_001366bc(value, handle2);
      if ((fvalue6 < fvalue8) && ((fvalue8 = gt_fpu_mul(gt_fpu_sub(fvalue8, 0.35f), 0.25f), 0.3f < fvalue8)))
      {
        fvalue8 = 0.3f;
      }
      if (entry2->f_744 < fvalue8)
      {
        entry2->f_744 = fvalue8;
        entry2->f_74a = 0x12;
      }
    }
    handle2 = handle2 + 1;
  }
  while (handle2 != 4);
  gen_callee_00136ef8(value);
  fvalue6 = 0.0f;
  if (0.01f < entry2->f_744)
  {
    fvalue6 = gt_fpu_add(entry2->f_744, 0.25f);
  }
  fvalue4 = 0.0f;
  handle2 = 0;
  fvalue7 = 0.2f;
  fvalue8 = 0.0f;
  do
  {
    entry3 = gen_callee3_00151300(value, handle2);
    if (entry2->f_d == '\0')
    {
      if (0.0f < entry3->f_e0)
      {
        fvalue2 = 0.0f;
        if (entry3->f_10c != '\0')
        {
          fvalue2 = gt_fpu_div(entry3->f_e0, 19600.0f);
        }
        fvalue = gt_fpu_mul(entry3->f_40, 0.072f);
        if (0.4f < fvalue)
        {
          fvalue2 = gt_fpu_add(fvalue2, gt_fpu_mul(gt_fpu_sub(fvalue, fvalue7), fvalue7));
        }
        if (1.0f < fvalue2)
        {
          fvalue2 = 1.0f;
        }
        fvalue8 = gt_fpu_add(fvalue8, fvalue2);
      }
      if ((handle2 < 2) && ((((state = entry3->f_e9, (state == '\x01') || (state == '\n'))) || (state == '\v')) || (state == '\x15')))
      {
        fvalue2 = gt_fpu_mul(gt_fpu_div(entry3->f_54, 2940.0f), gt_fpu_mul(entry2->f_6c4, 0.015625f));
        if (fvalue2 < 0.0f)
        {
          fvalue2 = gt_fpu_neg(fvalue2);
        }
        if (0.25f < fvalue2)
        {
          fvalue2 = 0.25f;
        }
        fvalue4 = gt_fpu_add(fvalue4, fvalue2);
      }
    }
    handle2 = handle2 + 1;
  }
  while (handle2 != 4);
  fvalue5 = gt_fpu_mul(gt_fpu_add(fvalue3, fvalue5), 1.5f);
  if (0.3f < fvalue5)
  {
    fvalue5 = 0.3f;
  }
  fvalue8 = gt_fpu_mul(fvalue8, 2.5f);
  if (0.4f < fvalue8)
  {
    fvalue8 = 0.4f;
  }
  fvalue4 = gt_fpu_add(fvalue4, fvalue4);
  if (0.5f < fvalue4)
  {
    fvalue4 = 0.5f;
  }
  fvalue8 = gt_fpu_add(fvalue8, fvalue4);
  value2->f_0 = (u8) (0.0f < fvalue4);
  if (fvalue8 < fvalue5)
  {
    fvalue8 = fvalue5;
  }
  if (fvalue8 < fvalue6)
  {
    fvalue8 = fvalue6;
  }
  fvalue5 = gt_fpu_add(entry2->f_73c, gt_fpu_mul(gt_fpu_add(gt_fpu_mul(gt_fpu_sub(fvalue8, entry2->f_738), 1000.0f), gt_fpu_mul(entry2->f_73c, -50.0f)), 0.016683333f));
  entry2->f_73c = fvalue5;
  entry2->f_738 = gt_fpu_add(entry2->f_738, gt_fpu_mul(fvalue5, 0.016683333f));
  return fvalue6;
}


