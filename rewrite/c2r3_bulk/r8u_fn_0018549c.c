/* GT PSP EBOOT 0x0018549c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void * r8u_call_001c7fd4(u32 p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9b4[];

void r8u_fn_0018549c(R8uV0018549c_0 * value, u32 value2)
{
    s32 tmp = 0;

    tmp = value->f_1e0;
    if (tmp == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    r8u_call_001c7fd4(tmp,value2);
    return;
}