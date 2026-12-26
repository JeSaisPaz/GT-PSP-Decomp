/* GT PSP EBOOT 0x001a7068 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0019f130(u32 p0);
extern u32 r8u_call_001a6c8c(u32 p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0acc[];

u32 r8u_fn_001a7068(u32 value)
{
    s32 tmp = 0;
    u32 tmp2 = 0;

    r8u_call_003304e0(r8u_data_004f0acc);
    tmp = r8u_call_001a6c8c(value);
    tmp2 = 0;
    if (tmp != 0) {
        tmp2 = r8u_call_0019f130(tmp);
    }
    r8u_call_0033057c(r8u_data_004f0acc);
    return tmp2;
}