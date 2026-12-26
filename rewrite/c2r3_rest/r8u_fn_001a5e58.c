/* GT PSP EBOOT 0x001a5e58 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_scalar_00488c14;
extern u32 r8u_scalar_00488c24;

void r8u_fn_001a5e58(float value, R8uV001a5e58_x * other, R8uV001a5e58_1 * third, R8uV001a5e58_3 * fourth)
{
    int tmp = 0;
    s32 tmp2 = 0;
    R8uV001a5e58_2 * ptr = 0;
    R8uV001a5e58_3 * ptr2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float ptr3[8];
    float ptr4[8];

    if (0.0f < value) {
        tmp9 = third->f_8 - third->f_0;
        tmp7 = third->f_c - third->f_4;
        tmp8 = (value * 0.5f) / r8u_sqrt(tmp9 * tmp9 + tmp7 * tmp7);
        tmp9 = tmp9 * tmp8;
        tmp7 = tmp7 * tmp8;
        tmp2 = 3;
        do {
            tmp = tmp2 != 0;
            tmp2 = tmp2 + -1;
        }  while (tmp);
        tmp2 = 2;
        do {
            tmp = tmp2 != -1;
            tmp2 = tmp2 + -1;
        }  while (tmp);
        ptr = (void *)(((float *)fourth)+ 2);
        ptr2 = fourth;
        tmp2 = 0;
        do {
            tmp4 = tmp2 + 1;
            if (fourth != 0) {
                tmp8 = ptr2->f_4;
                ptr4[tmp2 * 2] = ptr2->f_0;
                ptr4[tmp2 * 2 + 1] = tmp8;
            }
            tmp5 = third->f_0;
            tmp8 = third->f_4;
            tmp3 = tmp2 + 2;
            third = (void *)(((float *)third)+ 2);
            ptr2 = (void *)(((float *)ptr2)+ 4);
            ptr3[tmp2 * 2] = tmp7 + tmp5;
            ptr3[tmp2 * 2 + 1] = tmp8 - tmp9;
            if (fourth != 0) {
                tmp6 = ptr->f_4;
                ptr4[tmp4 * 2] = ptr->f_0;
                ptr4[tmp4 * 2 + 1] = tmp6;
            }
            ptr3[tmp4 * 2 + 1] = tmp9 + tmp8;
            ptr = (void *)(((float *)ptr)+ 4);
            ptr3[tmp4 * 2] = tmp5 - tmp7;
            tmp2 = tmp3;
        }  while (tmp3 != 4);
        ptr2 = (R8uV001a5e58_3 *)ptr4;
        if (fourth == 0) {
            ptr2 = 0;
        }
        r8u_vcfn_001a5e58_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5e58_0, other->f_0)->f_10c), other, r8u_scalar_00488c14, 4, ptr3, ptr2, 0);
    }  else {
        tmp2 = 1;
        do {
            tmp = tmp2 != 0;
            tmp2 = tmp2 + -1;
        }  while (tmp);
        for (tmp2 = 1;
        tmp2 != 0;
        tmp2 = tmp2 + -1) {
        }
        if (fourth == 0) {
            ptr4[0] = third->f_0;
        }  else {
            ptr3[0] = fourth->f_0;
            ptr3[1] = fourth->f_4;
            ptr4[0] = third->f_0;
        }
        ptr4[1] = third->f_4;
        if (fourth != 0) {
            ptr3[2] = fourth->f_10;
            ptr3[3] = fourth->f_14;
        }
        ptr4[3] = third->f_c;
        ptr4[2] = third->f_8;
        ptr2 = (void *)0;
        if (fourth != 0) {
            ptr2 = (R8uV001a5e58_3 *)ptr3;
        }
        r8u_vcfn_001a5e58_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a5e58_0, other->f_0)->f_10c), other, r8u_scalar_00488c24, 2, ptr4, ptr2, 0);
    }
    return;
}