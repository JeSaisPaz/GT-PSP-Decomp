/* GT PSP EBOOT 0x0018f480 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f042c[];

void r8u_fn_0018f480(R8uV0018f480_0 * value, s32 value2)
{
    r8u_call_003304e0(r8u_data_004f042c);
    if (value2 != 0) {
        r8u_call_00257a08(value2);
    }
    if (value->f_144 != 0) {
        r8u_call_00257930(value->f_144);
    }
    value->f_144 = value2;
    r8u_call_0033057c(r8u_data_004f042c);
    return;
}