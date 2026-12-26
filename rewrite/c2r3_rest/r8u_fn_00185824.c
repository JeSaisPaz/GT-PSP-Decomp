/* GT PSP EBOOT 0x00185824 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017f3d0(u32 p0, u32 p1, u32 p2);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9f0[];

void r8u_fn_00185824(u32 value, u32 value2, u32 value3, u32 value4)
{
    s32 ptr[4];

    (void)value;

    r8u_call_001856cc(ptr, value2);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_0049f9f0);
    }
    r8u_call_0017f3d0(ptr[0] + 0xf0,value3,value4);
    r8u_call_002579ec(ptr);
    return;
}