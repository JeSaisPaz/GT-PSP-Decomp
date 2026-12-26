/* GT PSP EBOOT 0x00442a5c - translated from EBOOT decompilation */
#include "r8u_t06.h"
#include "../include/gt_fpu.h"

void r8u_fn_00442a5c(R8uV00442a5c_0 * self, R8uV00442a5c_1 * other, R8uV00442a5c_0 * third)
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
    float tmp12;
    float tmp13;
    float tmp14;
    float tmp15;
    float tmp16;

    if (self == third) {
        tmp = self->f_0;
        tmp2 = other->f_8;
        tmp8 = other->f_4;
        tmp11 = other->f_c;
        tmp5 = self->f_4;
        tmp12 = other->f_18;
        tmp9 = other->f_14;
        tmp14 = other->f_1c;
        tmp7 = self->f_8;
        tmp3 = other->f_28;
        tmp16 = other->f_24;
        tmp13 = other->f_2c;
        tmp6 = other->f_3c;
        tmp4 = self->f_c;
        tmp10 = other->f_34;
        tmp15 = other->f_38;
        self->f_0 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, other->f_0), 0.0f), gt_fpu_mul(tmp5, other->f_10)), gt_fpu_mul(tmp7, other->f_20)), gt_fpu_mul(tmp4, other->f_30));
        self->f_4 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, tmp8), 0.0f), gt_fpu_mul(tmp5, tmp9)), gt_fpu_mul(tmp7, tmp16)), gt_fpu_mul(tmp4, tmp10));
        self->f_c = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, tmp11), 0.0f), gt_fpu_mul(tmp5, tmp14)), gt_fpu_mul(tmp7, tmp13)), gt_fpu_mul(tmp4, tmp6));
        self->f_8 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(tmp, tmp2), 0.0f), gt_fpu_mul(tmp5, tmp12)), gt_fpu_mul(tmp7, tmp3)), gt_fpu_mul(tmp4, tmp15));
    }  else {
        self->f_0 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_0), 0.0f), gt_fpu_mul(third->f_4, other->f_10)), gt_fpu_mul(third->f_8, other->f_20)), gt_fpu_mul(third->f_c, other->f_30));
        self->f_4 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_4), 0.0f), gt_fpu_mul(third->f_4, other->f_14)), gt_fpu_mul(third->f_8, other->f_24)), gt_fpu_mul(third->f_c, other->f_34));
        self->f_8 = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_8), 0.0f), gt_fpu_mul(third->f_4, other->f_18)), gt_fpu_mul(third->f_8, other->f_28)), gt_fpu_mul(third->f_c, other->f_38));
        self->f_c = gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(third->f_0, other->f_c), 0.0f), gt_fpu_mul(third->f_4, other->f_1c)), gt_fpu_mul(third->f_8, other->f_2c)), gt_fpu_mul(third->f_c, other->f_3c));
    }
    return;
}