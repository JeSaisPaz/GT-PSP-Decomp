/* GT PSP EBOOT 0x00199174 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern float r8u_call_003624a0(float p0);

u32 r8u_fn_00199174(float value, R8uV00199174_0 * value2)
{
    u32 tmp = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;

    tmp2 = value2->f_120;
    tmp4 = value2->f_134;
    tmp3 = (float)r8u_call_003624a0((tmp2 + value) / tmp4);
    tmp4 = tmp4 * tmp3;
    tmp3 = value2->f_124;
    value2->f_120 = tmp4;
    if (tmp4 < tmp3) {
        value2->f_120 = tmp3;
        tmp4 = tmp3;
    }
    tmp3 = value2->f_128;
    if (tmp3 < tmp4) {
        value2->f_120 = tmp3;
        tmp4 = tmp3;
    }
    tmp = value2->f_13c;
    if (tmp2 != tmp4) {
        tmp = tmp | 0x60;
        value2->f_13c = tmp;
    }
    return (tmp & 0x3f) >> 5;
}