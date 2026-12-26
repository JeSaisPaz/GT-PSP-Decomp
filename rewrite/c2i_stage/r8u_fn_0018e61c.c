/* GT PSP EBOOT 0x0018e61c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001622f8(u32 p0, u32 p1);
extern void r8u_call_001623bc(u32 p0, u32 p1);
extern void r8u_call_00166824(u32 p0, u32 p1);
extern void r8u_call_001fc5c0(void * p0, u32 p1);

void r8u_fn_0018e61c(R8uV0018e61c_0 * value, s32 value2)
{
    r8u_call_001fc5c0(value, value2);
    if (value2 == value->f_120) {
        r8u_call_00166824(value2,1);
        r8u_call_001623bc(value->f_120,1);
        r8u_call_001622f8(value->f_120,1);
        return;
    }
    return;
}