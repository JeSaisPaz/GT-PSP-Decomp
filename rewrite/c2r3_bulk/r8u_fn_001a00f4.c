/* GT PSP EBOOT 0x001a00f4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001a0070(void * p0);
extern void r8u_call_001b9330(void *, u32);
extern void r8u_call_00230f44(u32 p0, u32 p1);
extern void r8u_call_00232c3c(void * p0);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0d80[];

u32 r8u_fn_001a00f4(R8uV001a00f4_0 * value, u32 value2)
{
    s32 ptr[4];

    r8u_call_001b9330(value, value2);
    r8u_call_001a0070(value);
    r8u_call_00232c3c(ptr);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a0d80);
    }
    r8u_call_00230f44(ptr[0],value->f_12c);
    return r8u_call_002579ec(ptr);
}