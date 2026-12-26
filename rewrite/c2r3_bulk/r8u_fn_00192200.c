/* GT PSP EBOOT 0x00192200 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0598[];

void r8u_fn_00192200(R8uV00192200_0 * value, u32 value2)
{
    r8u_call_003304e0(r8u_data_004f0598);
    value->f_12c =(( value->f_12c) & 0xffffffe7)| (value2 & 3) << 3;
    r8u_call_0033057c(r8u_data_004f0598);
    return;
}