/* GT PSP EBOOT 0x001a4d6c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a4d3c(void * p0, void * p1);

void r8u_fn_001a4d6c(R8uV001a4d6c_0 * value, R8uV001a4d6c_1 * value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;

    tmp2 = value->f_b4;
    if (0.0f < *(float *)(void *)((u8 *)(GT_LOAD_P(void, value->f_b0)) + ((tmp2 * 0x40) + (0x34)))) {
        r8u_call_001a4d3c(value, value2);
        if (((value2->f_e0) & 0x2000) == 0) {
            if (((value2->f_e4) & 0x80) == 0) {
                tmp2 = value->f_b4;
                goto label_001a4de0;
            }
            tmp = value->f_13c;
        }  else {
            tmp = value->f_13c;
        }
        tmp2 = value->f_b4;
        value->f_13c = tmp + -1;
    }
    label_001a4de0: value->f_b4 = tmp2 + -1;
    return;
}