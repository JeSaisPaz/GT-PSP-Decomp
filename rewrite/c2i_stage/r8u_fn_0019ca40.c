/* GT PSP EBOOT 0x0019ca40 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_0019ca40(u32 value, R8uV0019ca40_0 * other)
{
    int tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;

    tmp4 = 0;
    tmp3 = 0;
    while( 1 ) {
        tmp2 = r8u_vcfn_0019ca40_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019ca40_1, other->f_0)->f_1c8), other);
        tmp = tmp2 <= tmp3;
        tmp3 = tmp3 + 1;
        if (tmp) break;
        *(u32 *)(void *)((u8 *)(other->f_a8) + ((tmp4) + (0x20))) = value;
        tmp4 = tmp4 + 0x28;
    }
    return;
}