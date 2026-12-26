/* GT PSP EBOOT 0x001a532c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_scalar_00488c00;
extern u32 r8u_scalar_00488c14;

void r8u_fn_001a532c(R8uV001a532c_x * self, R8uV001a532c_1 * other, R8uV001a532c_1 * third)
{
    int tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    s32 tmp5 = 0;
    float tmp6 = 0;
    s32 tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float ptr[36];
    float ptr2[36];

    tmp9 = other->f_0;
    tmp11 = other->f_8 - tmp9;
    tmp7 = (s32)(tmp11 * 0.015625f);
    tmp4 = tmp7 + 1;
    if (tmp7 - 1U < 7) {
        tmp7 = 0x11;
        do {
            tmp = tmp7 != 0;
            tmp7 = tmp7 + -1;
        }  while (tmp);
        tmp7 = 0x11;
        do {
            tmp = tmp7 != 0;
            tmp7 = tmp7 + -1;
        }  while (tmp);
        tmp10 = third->f_0;
        tmp13 = other->f_4;
        tmp8 = third->f_8 - tmp10;
        tmp14 = other->f_c;
        tmp7 = 0;
        tmp12 = third->f_c;
        tmp6 = third->f_4;
        if (-1 < tmp4) {
            tmp3 = 0;
            tmp2 = 8;
            tmp5 = tmp7;
            do {
                tmp3 = tmp3 + 1;
                ptr[tmp5 * 2] = tmp9;
                tmp7 = tmp5 + 2;
                ptr[tmp5 * 2 + 1] = tmp14;
                ptr2[tmp5 * 2] = tmp10;
                ptr2[tmp5 * 2 + 1] = tmp12;
                *(float *)(void *)((u8 *)(ptr) + ((tmp2))) = tmp9;
                tmp9 = tmp9 + tmp11 / (float)tmp4;
                *(float *)(void *)((u8 *)(ptr) + ((tmp2) + (4))) = tmp13;
                *(float *)(void *)((u8 *)(ptr2) + ((tmp2))) = tmp10;
                tmp10 = tmp10 + tmp8 / (float)tmp4;
                *(float *)(void *)((u8 *)(ptr2) + ((tmp2) + (4))) = tmp6;
                tmp2 = tmp2 + 0x10;
                tmp5 = tmp7;
            }  while (tmp3 <= tmp4);
        }
        r8u_vcfn_001a532c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a532c_0, self->f_0)->f_10c), self, r8u_scalar_00488c14, tmp7, ptr, ptr2, 0);
    }  else {
        r8u_vcfn_001a532c_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a532c_0, self->f_0)->f_10c), self, r8u_scalar_00488c00, 2, other, third, 0);
    }
    return;
}