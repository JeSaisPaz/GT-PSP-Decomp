/* GT PSP EBOOT 0x0044224c - translated from EBOOT decompilation */
#include "r8u_t05.h"
#include "../include/gt_fpu.h"

void r8u_fn_0044224c(R8uV0044224c_0 * self, R8uV0044224c_1 * other, R8uV0044224c_2 * third)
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

    tmp2 = other->f_8;
    tmp8 = other->f_4;
    tmp7 = other->f_0;
    tmp9 = other->f_c;
    tmp = third->f_0;
    tmp6 = third->f_4;
    tmp3 = third->f_8;
    tmp5 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_sub(0.5f, gt_fpu_mul(tmp8, tmp8)), gt_fpu_mul(tmp2, tmp2))), gt_fpu_mul(tmp6, gt_fpu_sub(gt_fpu_mul(tmp7, tmp8), gt_fpu_mul(tmp2, tmp9)))), gt_fpu_mul(tmp3, gt_fpu_add(gt_fpu_mul(tmp7, tmp2), gt_fpu_mul(tmp8, tmp9))));
    tmp4 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, gt_fpu_sub(gt_fpu_mul(tmp7, tmp2), gt_fpu_mul(tmp8, tmp9))), gt_fpu_mul(tmp6, gt_fpu_add(gt_fpu_mul(tmp7, tmp9), gt_fpu_mul(tmp8, tmp2)))), gt_fpu_mul(tmp3, gt_fpu_sub(gt_fpu_sub(0.5f, gt_fpu_mul(tmp7, tmp7)), gt_fpu_mul(tmp8, tmp8))));
    tmp = gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, gt_fpu_add(gt_fpu_mul(tmp7, tmp8), gt_fpu_mul(tmp2, tmp9))), gt_fpu_mul(tmp6, gt_fpu_sub(gt_fpu_sub(0.5f, gt_fpu_mul(tmp2, tmp2)), gt_fpu_mul(tmp7, tmp7)))), gt_fpu_mul(tmp3, gt_fpu_sub(gt_fpu_mul(tmp8, tmp2), gt_fpu_mul(tmp7, tmp9))));
    self->f_0 = gt_fpu_add(tmp5, tmp5);
    self->f_8 = gt_fpu_add(tmp4, tmp4);
    self->f_4 = gt_fpu_add(tmp, tmp);
    self->f_c = third->f_c;
    return;
}