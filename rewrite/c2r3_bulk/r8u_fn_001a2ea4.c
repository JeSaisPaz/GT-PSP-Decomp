/* GT PSP EBOOT 0x001a2ea4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0994[];

u32 r8u_fn_001a2ea4(R8uV001a2ea4_0 * value)
{
    u32 tmp = 0;

    r8u_call_003304e0(r8u_data_004f0994);
    tmp = value->f_18;
    r8u_call_0033057c(r8u_data_004f0994);
    return tmp;
}