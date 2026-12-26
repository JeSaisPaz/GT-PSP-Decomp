/* GT PSP EBOOT 0x00189b58 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00249764(void * p0);
extern void r8u_call_00249b50(void * p0, u32 p1);
extern GT_PTR32(R8uV00189b58_0) r8u_scalar_004f28e8;

s32 r8u_fn_00189b58(void * value, s32 value2)
{
    s8 tmp = 0;
    s32 tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;

    tmp4 = GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_2c;
    GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_58 =( GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_58) & 0xfffeffff;
    r8u_call_00249b50(GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8),*(u32 *)(void *)((u8 *)(value) + ((value2 * 4) + (0x228))));
    r8u_call_00249764(GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8));
    tmp = *(s8 *)(void *)((u8 *)(value) + ((value2) + (0x428)));
    tmp3 = (GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_68 + 14.0f) * GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_24;
    tmp2 = (s32)(((GT_LOAD_P(R8uV00189b58_0, r8u_scalar_004f28e8)->f_2c - tmp4) + tmp3 * -0.5f) / tmp3) + 1;
    *(s8 *)(void *)((u8 *)(value) + ((value2) + (0x428))) = (char)tmp2;
    return tmp2 - tmp;
}