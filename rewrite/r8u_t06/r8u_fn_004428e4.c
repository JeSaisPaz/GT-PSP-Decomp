/* GT PSP EBOOT 0x004428e4 - translated from EBOOT decompilation */
#include "r8u_t06.h"
#include "../include/gt_fpu.h"

void r8u_fn_004428e4(R8uV004428e4_0 * self, R8uV004428e4_1 * other, R8uV004428e4_0 * third)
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

    if (self == third) {
        tmp6 = self->f_0;
        tmp = other->f_8;
        tmp4 = other->f_4;
        tmp5 = self->f_4;
        tmp2 = other->f_10;
        tmp8 = other->f_14;
        tmp7 = other->f_20;
        tmp3 = self->f_8;
        tmp9 = other->f_1c;
        self->f_0 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp6, other->f_0), 0.0f), gt_fpu_mul(tmp5, other->f_c)), gt_fpu_mul(tmp3, other->f_18));
        self->f_8 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp6, tmp), 0.0f), gt_fpu_mul(tmp5, tmp8)), gt_fpu_mul(tmp3, tmp7));
        self->f_4 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp6, tmp4), 0.0f), gt_fpu_mul(tmp5, tmp2)), gt_fpu_mul(tmp3, tmp9));
    }  else {
        self->f_0 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_0), 0.0f), gt_fpu_mul(third->f_4, other->f_c)), gt_fpu_mul(third->f_8, other->f_18));
        self->f_4 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_4), 0.0f), gt_fpu_mul(third->f_4, other->f_10)), gt_fpu_mul(third->f_8, other->f_1c));
        self->f_8 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_8), 0.0f), gt_fpu_mul(third->f_4, other->f_14)), gt_fpu_mul(third->f_8, other->f_20));
    }
    return;
}