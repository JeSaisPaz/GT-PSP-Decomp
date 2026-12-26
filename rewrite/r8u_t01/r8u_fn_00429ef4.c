/* GT PSP EBOOT 0x00429ef4 - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern void r8u_call_003816b0(u32 p0, u32 p1, void * p2);

void r8u_fn_00429ef4(R8uV00429ef4_0 * value)
{
    u8 ptr[4];
    s32 tmp;
    u32 tmp2;
    s32 tmp3;

    tmp2 = value->f_18;
    tmp = value->f_14;
    tmp3 = value->f_1c;
    value->f_1c = 0;
    value->f_14 = 0;
    value->f_18 = 0;
    r8u_call_003816b0(tmp,tmp2,ptr);
    if (tmp != 0) {
        r8u_call_00331254(tmp,((tmp3 - tmp) >> 2) << 2,4);
    }
    return;
}