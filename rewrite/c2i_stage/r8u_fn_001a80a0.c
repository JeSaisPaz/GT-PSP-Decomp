/* GT PSP EBOOT 0x001a80a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_scalar_00488c14;

void r8u_fn_001a80a0(float value, float value2, float value3, float value4, R8uV001a80a0_x * arg_ptr_4)
{
    int tmp = 0;
    s32 tmp2 = 0;
    float vertex[8] = { 0 };


    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    vertex[5] = value2 + value4;
    vertex[2] = value + value3;
    vertex[0] = value;
    vertex[1] = value2;
    vertex[3] = value2;
    vertex[4] = value;
    vertex[6] = vertex[2];
    vertex[7] = vertex[5];
    r8u_vcfn_001a80a0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a80a0_0, arg_ptr_4->f_0)->f_10c), arg_ptr_4, r8u_scalar_00488c14, 4, vertex, 0, 0);
    return;
}