/* GT PSP EBOOT 0x0044236c - translated from EBOOT decompilation */
#include "r8u_t05.h"

void r8u_fn_0044236c(R8uV0044236c_0 * self, R8uV0044236c_1 * other)
{
  float tmp;
  float tmp2;
  float tmp3;
  float tmp4;
  float tmp5;
  float tmp6;
  float tmp7;
  float tmp8;
  float tmp9;
  float tmp10;
  float tmp11;
  tmp10 = other->f_18;
  tmp6 = other->f_c;
  tmp9 = other->f_10;
  tmp8 = other->f_1c;
  tmp11 = gt_fpu_mul(tmp9, gt_fpu_neg(tmp10));
  tmp4 = other->f_8;
  tmp3 = other->f_4;
  tmp5 = other->f_14;
  tmp7 = other->f_0;
  tmp2 = other->f_20;
  tmp = gt_fpu_add(gt_fpu_sub(gt_fpu_sub(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp4, tmp11), gt_fpu_mul(tmp4, gt_fpu_mul(tmp6, tmp8))), gt_fpu_mul(tmp5, gt_fpu_mul(tmp3, tmp10))), gt_fpu_mul(tmp5, gt_fpu_mul(tmp7, tmp8))), gt_fpu_mul(tmp2, gt_fpu_mul(tmp3, tmp6))), gt_fpu_mul(tmp2, gt_fpu_mul(tmp7, tmp9)));
  if (tmp != 0.0f)
  {
    tmp = gt_fpu_div(1.0f, tmp);
    self->f_20 = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp7, tmp9), gt_fpu_mul(tmp6, tmp3)));
    self->f_0 = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp9, tmp2), gt_fpu_mul(tmp8, tmp5)));
    self->f_c = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp5, tmp10), gt_fpu_mul(tmp6, tmp2)));
    self->f_18 = gt_fpu_mul(tmp, gt_fpu_add(tmp11, gt_fpu_mul(tmp6, tmp8)));
    self->f_4 = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp4, tmp8), gt_fpu_mul(tmp3, tmp2)));
    self->f_10 = gt_fpu_mul(tmp, gt_fpu_add(gt_fpu_mul(tmp4, gt_fpu_neg(tmp10)), gt_fpu_mul(tmp7, tmp2)));
    self->f_1c = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp3, tmp10), gt_fpu_mul(tmp7, tmp8)));
    self->f_8 = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp3, tmp5), gt_fpu_mul(tmp9, tmp4)));
    self->f_14 = gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp4, tmp6), gt_fpu_mul(tmp7, tmp5)));
  }
  return;
}
