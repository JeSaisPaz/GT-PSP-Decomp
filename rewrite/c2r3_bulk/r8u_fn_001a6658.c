/* GT PSP EBOOT 0x001a6658 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257a78(u32 p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

u32 r8u_fn_001a6658(u32 value, s32 value2)
{
    r8u_call_003304e0(r8u_data_004f0acc);
    r8u_call_00257a78(value,value2 + 0x68);
    r8u_call_0033057c(r8u_data_004f0acc);
    return value;
}