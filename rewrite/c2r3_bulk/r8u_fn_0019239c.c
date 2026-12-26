/* GT PSP EBOOT 0x0019239c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0598[];

u32 r8u_fn_0019239c(R8uV0019239c_0 * value)
{
    u32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f0598);
    tmp = value->f_12c;
    r8u_call_0033057c(r8u_data_004f0598);
    return (tmp & 0x1f) >> 3;
}