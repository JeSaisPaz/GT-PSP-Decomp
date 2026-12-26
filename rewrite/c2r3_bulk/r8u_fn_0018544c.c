/* GT PSP EBOOT 0x0018544c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001c7fe4(u32 p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9b4[];

u32 r8u_fn_0018544c(u32 value, R8uV0018544c_0 * value2)
{
    s32 tmp = 0;

    tmp = value2->f_1e0;
    if (tmp == 0) {
        r8u_call_00257b7c(r8u_data_0049f9b4);
    }
    r8u_call_001c7fe4(value,tmp);
    return value;
}