/* GT PSP EBOOT 0x001a7274 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001a3414(u32 p0, void * p1);
extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

u32 r8u_fn_001a7274(R8uV001a7274_0 * value)
{
    r8u_call_003304e0(r8u_data_004f0acc);
    if (value->f_68 != 0) {
        r8u_call_001a3414(value->f_68,value);
    }
    return r8u_call_0033057c(r8u_data_004f0acc);
}