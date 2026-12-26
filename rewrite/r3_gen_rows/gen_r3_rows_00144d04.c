/* GT PSP EBOOT 0x00144d04 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_00144d04(GenObj_r3_rows_arg0_4be7d4 *value, GenObj_r3_rows_arg1_0e669a *object2)
{
  GenObj_r3_rows_00144d04_tmp *entry;
  GenObj_r3_rows_00144d04_tmp *entry2;
  float fvalue;
  float fvalue2;
  float result;
  float result2;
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
  float fvalue18;
  float fvalue19;
  float result3;
  fvalue8 = object2->f_0;
  gen_callee_00145a08(value);
  fvalue2 = gen_callee_00143a30(&value->f_270);
  fvalue5 = value->f_1400;
  fvalue = value->f_1408;
  fvalue4 = value->f_1404;
  fvalue6 = (float) (value->f_13e0 + (-0x41a));
  fvalue13 = gt_fpu_add(fvalue8, fvalue2);
  fvalue2 = gt_fpu_mul(gt_fpu_add(value->f_1350, value->f_1354), 0.5f);
  if (fvalue6 < 0.0f)
  {
    fvalue6 = gt_fpu_add(gt_fpu_div(gt_fpu_mul(fvalue6, fvalue6), 144400.0f), 0.85f);
    if (fvalue6 < 1.0f)
    {
      fvalue6 = 1.0f;
    }
    fvalue2 = gt_fpu_mul(fvalue2, fvalue6);
  }
  if (value->f_140f == '\a')
  {
    fvalue2 = gt_fpu_mul(fvalue2, gt_fpu_add(gt_fpu_div(value->f_141c, value->f_13cc), 1.0f));
  }
  entry = gen_callee2_0013e68c(value, 0, 0);
  entry2 = gen_callee2_0013e68c(value, 2, 0);
  fvalue9 = gt_fpu_add(gt_fpu_mul(gt_fpu_add(value->f_13d0, gt_fpu_mul(value->f_1404, 2500.0005f)), 0.5f), value->f_3a4);
  fvalue7 = gt_fpu_add(gt_fpu_mul(gt_fpu_add(value->f_13d4, gt_fpu_mul(value->f_1408, 2500.0005f)), 0.5f), value->f_418);
  fvalue11 = gt_fpu_mul(entry->f_8, value->f_1350);
  fvalue10 = gt_fpu_mul(entry2->f_8, value->f_1354);
  fvalue12 = gt_fpu_mul(gt_fpu_add(gt_fpu_mul(entry->f_8, value->f_24), gt_fpu_mul(entry2->f_8, value->f_20)), 0.6896551f);
  result = gen_callee_00142c58(fvalue9, value, 0);
  result2 = gen_callee_00142c58(fvalue7, value, 2);
  fvalue6 = gen_callee_001427ac(result, ((void *) entry) + 0x224);
  fvalue3 = gen_callee_001427ac(result2, ((void *) entry2) + 0x224);
  fvalue16 = gt_fpu_mul(fvalue7, gt_fpu_mul(fvalue10, fvalue3));
  fvalue14 = gt_fpu_mul(fvalue9, gt_fpu_mul(fvalue11, fvalue6));
  fvalue17 = gt_fpu_add(fvalue16, fvalue16);
  fvalue15 = gt_fpu_add(fvalue14, fvalue14);
  if (value->f_270 == '\0')
  {
    fvalue3 = gt_fpu_mul(fvalue13, 7.84f);
    fvalue6 = 0.0f;
  }
  else
    if (value->f_270 == '\x01')
  {
    fvalue6 = gt_fpu_mul(fvalue13, 7.84f);
    fvalue3 = 0.0f;
  }
  else
  {
    fvalue3 = gt_fpu_mul(gt_fpu_mul(fvalue13, 0.5f), 7.84f);
    fvalue6 = fvalue3;
  }
  fvalue6 = gt_fpu_sub(gt_fpu_mul(fvalue15, fvalue15), gt_fpu_mul(fvalue6, fvalue6));
  fvalue3 = gt_fpu_sub(gt_fpu_mul(fvalue17, fvalue17), gt_fpu_mul(fvalue3, fvalue3));
  if (fvalue6 < 0.0f)
  {
    fvalue6 = 0.0f;
  }
  if (fvalue3 < 0.0f)
  {
    fvalue3 = 0.0f;
  }
  fvalue6 = gen_callee_00345d7c(fvalue6);
  fvalue3 = gen_callee_00345d7c(fvalue3);
  fvalue6 = gt_fpu_div(fvalue6, fvalue15);
  fvalue3 = gt_fpu_div(fvalue3, fvalue17);
  if (fvalue6 < 0.1f)
  {
    fvalue6 = 0.1f;
  }
  if (fvalue3 < 0.1f)
  {
    fvalue3 = 0.1f;
  }
  fvalue18 = gen_callee_00345d7c(1.05f);
  result3 = gen_callee_00345d7c(gt_fpu_mul(fvalue18, 1.1024998f));
  fvalue19 = gen_callee_00345d7c(result3);
  fvalue6 = gt_fpu_mul(gt_fpu_mul(gt_fpu_add(gt_fpu_mul(fvalue6, fvalue11), gt_fpu_mul(fvalue3, fvalue10)), 0.5f), gt_fpu_add(gt_fpu_mul(gt_fpu_mul(gt_fpu_sub(fvalue19, 1.0f), 29.0f), gt_fpu_sub(fvalue12, 1.0f)), 1.0f));
  fvalue6 = gt_fpu_mul(fvalue13, gt_fpu_mul(fvalue13, gt_fpu_mul(fvalue6, fvalue6)));
  fvalue6 = gt_fpu_div(gt_fpu_mul(fvalue6, gt_fpu_sqrt(object2->f_4)), gt_fpu_mul(value->f_68, gt_fpu_sqrt(value->f_68)));
  fvalue6 = gt_fpu_mul(fvalue2, gt_fpu_mul(gt_fpu_add(gt_fpu_sub(gt_fpu_mul(gt_fpu_add(fvalue4, fvalue), 0.5f), gt_fpu_add(gt_fpu_mul(gt_fpu_sub(fvalue5, 0.4f), 0.4f), 0.4f)), 1.0f), fvalue6));
  return gt_fpu_mul(gt_fpu_div(gt_fpu_sqrt(gt_fpu_sqrt(gt_fpu_sqrt(fvalue6))), 2.5f), 0.8f);
}

