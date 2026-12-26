/* GT PSP EBOOT 0x00189c1c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001899c0(void * p0);
extern void r8u_call_001899e8(void * p0, void * p1, u32 p2, u32 p3);
extern u32 r8u_call_00189b58(void * p0, u32 p1);
extern void r8u_call_00249738(float p0, float p1, void * p2);
extern GT_PTR32(R8uV00189c1c_1) r8u_scalar_004f28e8;

void r8u_fn_00189c1c(float value, R8uV00189c1c_0 * value2)
{
    s32 tmp = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    s32 ptr[4];

    tmp3 = value2->f_4b8;
    if (0.0f < tmp3) {
        value2->f_4b8 = tmp3 + ((float)value2->f_4bc - tmp3) * 0.2f;
    }
    r8u_call_001899c0(value2);
    tmp3 = (GT_LOAD_P(R8uV00189c1c_1, r8u_scalar_004f28e8)->f_68 + 14.0f) * GT_LOAD_P(R8uV00189c1c_1, r8u_scalar_004f28e8)->f_24;
    ptr[0] = value2->f_220;
    tmp4 = (value - tmp3 * (float)value2->f_4a8) + tmp3 * (value2->f_4b8 + 1.0f) + GT_LOAD_P(R8uV00189c1c_1, r8u_scalar_004f28e8)->f_68 * GT_LOAD_P(R8uV00189c1c_1, r8u_scalar_004f28e8)->f_24;
    if (ptr[0] != value2->f_224) {
        do {
            tmp2 = tmp3 * (float)(s32)*(s8 *)(void *)((u8 *)(value2) + ((ptr[0]) + (0x428)));
            if (!((tmp4) <= (-tmp2))) {
                if (value <= tmp4) {
                    return;
                }
                r8u_call_00249738(0.0f,tmp4,GT_LOAD_P(R8uV00189c1c_1, r8u_scalar_004f28e8));
                tmp = r8u_call_00189b58(value2,ptr[0]);
                value2->f_4b8 = value2->f_4b8 + (float)tmp;
                if (value2->f_4c0 != '\0') {
                    value2->f_4bc = tmp + value2->f_4bc;
                }
                tmp2 = tmp3 * (float)(s32)*(s8 *)(void *)((u8 *)(value2) + ((ptr[0]) + (0x428)));
            }
            tmp4 = tmp4 + tmp2;
            r8u_call_001899e8(value2,ptr,0x80,1);
        }  while (ptr[0] != value2->f_224);
    }
    return;
}