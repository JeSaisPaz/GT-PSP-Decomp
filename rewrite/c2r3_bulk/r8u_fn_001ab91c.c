/* GT PSP EBOOT 0x001ab91c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0aa4[];

s32 r8u_fn_001ab91c(R8uV001ab91c_0 * value)
{
    s32 tmp = 0;
    s32 tmp2 = 0;

    r8u_call_003304e0(r8u_data_004f0aa4);
    tmp = value->f_30;
    tmp2 = value->f_34;
    r8u_call_0033057c(r8u_data_004f0aa4);
    return( tmp2 - tmp) >> 2;
}