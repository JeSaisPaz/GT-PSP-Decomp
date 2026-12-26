/* GT PSP EBOOT 0x001a8110 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a80a0(float p0, float p1, float p2, float p3, u32 p4);

void r8u_fn_001a8110(float value, float value2, float value3, float value4, u32 value5)
{
    u32 tmp = 0;
    float tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;

    tmp = 0x40000000;
    tmp4 = value4 + 4.0f;
    tmp2 = value2 - 2.0f;
    tmp3 = value - 2.0f;
    r8u_call_001a80a0(tmp3, tmp2, 0x40000000, tmp4, value5);
    r8u_call_001a80a0(tmp3,tmp2,value3 + 4.0f,tmp,value5);
    r8u_call_001a80a0(tmp3,value2 + value4,value3 + 4.0f,tmp,value5);
    r8u_call_001a80a0(value + value3,tmp2,tmp,tmp4,value5);
    return;
}