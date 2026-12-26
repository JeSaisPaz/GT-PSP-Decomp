/* GT PSP EBOOT 0x00442184 - translated from EBOOT decompilation */
#include "r8u_t05.h"
#include "../include/gt_fpu.h"

void r8u_fn_00442184(R8uV00442184_0 * self, R8uV00442184_1 * other, R8uV00442184_2 * third)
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

    tmp5 = other->f_8;
    tmp = other->f_4;
    tmp8 = other->f_0;
    tmp6 = gt_fpu_add(tmp, tmp);
    tmp2 = gt_fpu_add(tmp8, tmp8);
    tmp3 = other->f_c;
    tmp11 = gt_fpu_mul(tmp5, gt_fpu_add(tmp5, tmp5));
    tmp10 = gt_fpu_mul(tmp3, gt_fpu_add(tmp5, tmp5));
    tmp7 = third->f_8;
    tmp4 = third->f_0;
    tmp9 = third->f_4;
    self->f_3c = 1.0f;
    self->f_0 = gt_fpu_sub(gt_fpu_sub(1.0f, gt_fpu_mul(tmp, tmp6)), tmp11);
    self->f_10 = gt_fpu_sub(gt_fpu_mul(tmp, tmp2), tmp10);
    self->f_20 = gt_fpu_add(gt_fpu_mul(tmp5, tmp2), gt_fpu_mul(tmp3, tmp6));
    self->f_30 = tmp4;
    self->f_4 = gt_fpu_add(gt_fpu_mul(tmp, tmp2), tmp10);
    self->f_14 = gt_fpu_sub(gt_fpu_sub(1.0f, tmp11), gt_fpu_mul(tmp8, tmp2));
    self->f_24 = gt_fpu_sub(gt_fpu_mul(tmp5, tmp6), gt_fpu_mul(tmp3, tmp2));
    self->f_34 = tmp9;
    self->f_8 = gt_fpu_sub(gt_fpu_mul(tmp5, tmp2), gt_fpu_mul(tmp3, tmp6));
    self->f_18 = gt_fpu_add(gt_fpu_mul(tmp3, tmp2), gt_fpu_mul(tmp5, tmp6));
    self->f_28 = gt_fpu_sub(gt_fpu_sub(1.0f, gt_fpu_mul(tmp8, tmp2)), gt_fpu_mul(tmp, tmp6));
    self->f_38 = tmp7;
    self->f_c = 0.0f;
    self->f_1c = 0.0f;
    self->f_2c = 0.0f;
    return;
}