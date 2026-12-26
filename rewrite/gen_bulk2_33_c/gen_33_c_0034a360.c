/* GT PSP EBOOT 0x0034a360 - leaf helper */
#include "gen_bulk2_33_c.h"
#include "../include/gt_fpu.h"

void gen_33_c_0034a360(float fvalue, float fvalue2, float fvalue3, float fvalue4, GenObj_33_c_arg4_9256ca *object5)
{
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  fvalue6 = gen_callee_00345f68(gt_fpu_mul(fvalue, 0.5f));
  fvalue10 = gt_fpu_mul(fvalue6, fvalue3);
  fvalue5 = gt_fpu_neg(fvalue10);
  fvalue8 = gt_fpu_div(1.0f, gt_fpu_sub(fvalue4, fvalue3));
  fvalue9 = gt_fpu_div(1.0f, gt_fpu_sub(fvalue10, fvalue5));
  fvalue7 = gt_fpu_div(1.0f, gt_fpu_sub(gt_fpu_mul(fvalue10, fvalue2), gt_fpu_mul(fvalue5, fvalue2)));
  object5->f_2c = -1.0f;
  object5->f_3c = 0.0f;
  object5->f_10 = 0.0f;
  object5->f_30 = 0.0f;
  object5->f_4 = 0.0f;
  object5->f_34 = 0.0f;
  object5->f_28 = gt_fpu_mul(fvalue8, gt_fpu_neg(gt_fpu_add(fvalue3, fvalue4)));
  object5->f_38 = gt_fpu_mul(fvalue8, gt_fpu_mul(fvalue3, gt_fpu_mul(fvalue4, -2.0f)));
  object5->f_14 = gt_fpu_mul(fvalue9, gt_fpu_add(fvalue3, fvalue3));
  object5->f_0 = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue3, fvalue3));
  object5->f_20 = gt_fpu_mul(fvalue7, gt_fpu_add(gt_fpu_mul(fvalue5, fvalue2), gt_fpu_mul(fvalue10, fvalue2)));
  object5->f_24 = gt_fpu_mul(fvalue9, gt_fpu_add(fvalue10, fvalue5));
  object5->f_8 = 0.0f;
  object5->f_18 = 0.0f;
  object5->f_c = 0.0f;
  object5->f_1c = 0.0f;
  return;
}
