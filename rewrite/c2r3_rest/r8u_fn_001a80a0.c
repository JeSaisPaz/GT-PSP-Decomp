/* GT PSP EBOOT 0x001a80a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_scalar_00488c14;

void r8u_fn_001a80a0(float value, float value2, float value3, float value4, R8uV001a80a0_x * arg_ptr_4)
{
    int tmp = 0;
    s32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;

    (void)tmp4;
    (void)tmp6;
    (void)tmp7;
    (void)tmp9;
    (void)tmp10;

    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    tmp8 = value2 + value4;
    tmp5 = value + value3;
    tmp3 = value;
    tmp4 = value2;
    tmp6 = value2;
    tmp7 = value;
    tmp9 = tmp5;
    tmp10 = tmp8;
    r8u_vcfn_001a80a0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a80a0_0, arg_ptr_4->f_0)->f_10c), arg_ptr_4, r8u_scalar_00488c14, 4, &tmp3, 0, 0);
    return;
}