/* GT PSP EBOOT 0x001a2f84 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0994[];

void r8u_fn_001a2f84(R8uV001a2f84_0 * value, u32 value2)
{
    r8u_call_003304e0(r8u_data_004f0994);
    value->f_1c = value2;
    r8u_call_0033057c(r8u_data_004f0994);
    return;
}