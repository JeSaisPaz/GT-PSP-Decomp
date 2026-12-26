/* GT PSP EBOOT 0x001abf3c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001abe84(u32 p0, u32 p1);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

void r8u_fn_001abf3c(u32 value, u32 value2)
{
    r8u_call_003304e0(r8u_data_004f0acc);
    r8u_call_001abe84(value,value2);
    r8u_call_0033057c(r8u_data_004f0acc);
    return;
}