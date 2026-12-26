/* GT PSP EBOOT 0x0044ea3c - translated from EBOOT decompilation */
#include "r8u_t10.h"
#include "../include/gt_fpu.h"

extern float r8u_call_003459b8(float p0);
extern float r8u_call_00346430(float p0, float p1);
extern float r8u_call_0044e50c(float p0);

void r8u_fn_0044ea3c(R8uV0044ea3c_0 * self, R8uV0044ea3c_1 * other, R8uV0044ea3c_2 * third, R8uV0044ea3c_3 * fourth)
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

    tmp3 = self->f_c;
    tmp = self->f_8;
    tmp5 = self->f_0;
    tmp7 = self->f_4;
    tmp4 = gt_fpu_add(gt_fpu_mul(tmp5, tmp7), gt_fpu_mul(tmp, tmp3));
    tmp10 = 0.5f;
    tmp9 = gt_fpu_mul(tmp5, tmp);
    tmp8 = gt_fpu_mul(tmp, tmp);
    tmp6 = gt_fpu_mul(tmp5, tmp3);
    tmp2 = r8u_call_0044e50c(gt_fpu_add(tmp4, tmp4));
    fourth->f_0 = tmp2;
    tmp4 = r8u_call_003459b8(tmp2);
    if (tmp4 == 0.0f) {
        other->f_0 = 0.0f;
        tmp2 = r8u_call_00346430(gt_fpu_add(tmp9, gt_fpu_mul(tmp7, tmp3)), gt_fpu_sub(gt_fpu_sub(tmp10, gt_fpu_mul(tmp5, tmp5)), gt_fpu_mul(tmp7, tmp7)));
        third->f_0 = tmp2;
    }  else {
        tmp2 = r8u_call_00346430(gt_fpu_neg(gt_fpu_sub(gt_fpu_mul(tmp7, tmp), tmp6)), gt_fpu_sub(gt_fpu_sub(tmp10, tmp8), gt_fpu_mul(tmp5, tmp5)));
        other->f_0 = tmp2;
        tmp2 = r8u_call_00346430(gt_fpu_neg(gt_fpu_sub(tmp9, gt_fpu_mul(tmp7, tmp3))), gt_fpu_sub(gt_fpu_sub(tmp10, gt_fpu_mul(tmp7, tmp7)), tmp8));
        third->f_0 = tmp2;
    }
    return;
}