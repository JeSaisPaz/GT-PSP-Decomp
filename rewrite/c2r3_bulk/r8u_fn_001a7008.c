/* GT PSP EBOOT 0x001a7008 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0019f01c(u32 p0, u32 p1);
extern u32 r8u_call_001a6c8c(u32 p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

void r8u_fn_001a7008(u32 value, u32 value2)
{
    s32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f0acc);
    tmp = r8u_call_001a6c8c(value);
    if (tmp != 0) {
        r8u_call_0019f01c(tmp,value2);
    }
    r8u_call_0033057c(r8u_data_004f0acc);
    return;
}