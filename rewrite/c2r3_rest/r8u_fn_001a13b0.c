/* GT PSP EBOOT 0x001a13b0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019f54c(void * p0, void * p1);
extern void r8u_call_001a1360(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0d28[];

void r8u_fn_001a13b0(u8 * self, u8 * other)
{
    s32 ptr[4];

    (void)self;

    r8u_call_0019f54c(ptr, other);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a0d28);
    }
    r8u_call_001a1360(ptr[0]);
    r8u_call_002579ec(ptr);
    return;
}