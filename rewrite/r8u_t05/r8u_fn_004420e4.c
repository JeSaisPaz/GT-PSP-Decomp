/* GT PSP EBOOT 0x004420e4 - translated from EBOOT decompilation */
#include "r8u_t05.h"

void r8u_fn_004420e4(R8uV004420e4_0 * self, R8uV004420e4_1 * other)
{
  float tmp;
  float tmp2;
  float tmp3;
  float tmp4;
  float tmp5;
  float tmp6;
  float tmp7;
  float tmp8;
  tmp2 = other->f_8;
  tmp3 = other->f_4;
  tmp4 = other->f_0;
  tmp7 = gt_fpu_add(tmp3, tmp3);
  tmp = gt_fpu_add(tmp4, tmp4);
  tmp5 = other->f_c;
  tmp8 = gt_fpu_mul(tmp2, gt_fpu_add(tmp2, tmp2));
  tmp6 = gt_fpu_mul(tmp5, gt_fpu_add(tmp2, tmp2));
  self->f_20 = gt_fpu_sub(gt_fpu_sub(1.0f, gt_fpu_mul(tmp4, tmp)), gt_fpu_mul(tmp3, tmp7));
  self->f_0 = gt_fpu_sub(gt_fpu_sub(1.0f, gt_fpu_mul(tmp3, tmp7)), tmp8);
  self->f_c = gt_fpu_sub(gt_fpu_mul(tmp3, tmp), tmp6);
  self->f_18 = gt_fpu_add(gt_fpu_mul(tmp2, tmp), gt_fpu_mul(tmp5, tmp7));
  self->f_4 = gt_fpu_add(gt_fpu_mul(tmp3, tmp), tmp6);
  self->f_10 = gt_fpu_sub(gt_fpu_sub(1.0f, tmp8), gt_fpu_mul(tmp4, tmp));
  self->f_1c = gt_fpu_sub(gt_fpu_mul(tmp2, tmp7), gt_fpu_mul(tmp5, tmp));
  self->f_8 = gt_fpu_sub(gt_fpu_mul(tmp2, tmp), gt_fpu_mul(tmp5, tmp7));
  self->f_14 = gt_fpu_add(gt_fpu_mul(tmp5, tmp), gt_fpu_mul(tmp2, tmp7));
  return;
}
