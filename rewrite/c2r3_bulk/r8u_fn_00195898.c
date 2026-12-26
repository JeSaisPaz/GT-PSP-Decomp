/* GT PSP EBOOT 0x00195898 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f05fc[];

void r8u_fn_00195898(R8uV00195898_0 * value, s32 value2)
{
    r8u_call_003304e0(r8u_data_004f05fc);
    if (value2 != 0) {
        r8u_call_00257a08(value2);
    }
    if (value->f_138 != 0) {
        r8u_call_00257930(value->f_138);
    }
    value->f_138 = value2;
    r8u_call_0033057c(r8u_data_004f05fc);
    return;
}