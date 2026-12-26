/* GT PSP EBOOT 0x0044e910 - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern float r8u_call_003459b8(float p0);
extern float r8u_call_00346430(float p0, float p1);
extern float r8u_call_0044e50c(float p0);

void r8u_fn_0044e910(R8uV0044e910_0 * self, R8uV0044e910_1 * other, R8uV0044e910_2 * third, R8uV0044e910_3 * fourth)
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
  tmp = self->f_8;
  tmp4 = self->f_c;
  tmp5 = self->f_0;
  tmp7 = self->f_4;
  tmp10 = 0.5f;
  tmp9 = gt_fpu_mul(tmp5, tmp5);
  tmp6 = gt_fpu_mul(tmp5, tmp4);
  tmp8 = gt_fpu_mul(tmp7, tmp7);
  tmp2 = r8u_call_0044e50c(gt_fpu_mul(gt_fpu_sub(gt_fpu_mul(tmp5, tmp), gt_fpu_mul(tmp7, tmp4)), -2.0f));
  third->f_0 = tmp2;
  tmp3 = r8u_call_003459b8(tmp2);
  if (tmp3 == 0.0f)
  {
    other->f_0 = 0.0f;
    tmp2 = r8u_call_00346430(gt_fpu_neg(gt_fpu_sub(gt_fpu_mul(tmp5, tmp7), gt_fpu_mul(tmp, tmp4))), gt_fpu_sub(gt_fpu_sub(tmp10, gt_fpu_mul(tmp, tmp)), tmp9));
    fourth->f_0 = tmp2;
  }
  else
  {
    tmp2 = r8u_call_00346430(gt_fpu_add(tmp6, gt_fpu_mul(tmp7, tmp)), gt_fpu_sub(gt_fpu_sub(tmp10, tmp9), tmp8));
    other->f_0 = tmp2;
    tmp2 = r8u_call_00346430(gt_fpu_add(gt_fpu_mul(tmp5, tmp7), gt_fpu_mul(tmp, tmp4)), gt_fpu_sub(gt_fpu_sub(tmp10, tmp8), gt_fpu_mul(tmp, tmp)));
    fourth->f_0 = tmp2;
  }
  return;
}
