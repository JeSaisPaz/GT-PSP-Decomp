/* GT PSP EBOOT 0x001857d0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017f3d0(u32 p0, u32 p1, u32 p2);
extern void r8u_call_001856cc(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9f0[];

void r8u_fn_001857d0(u8 * self, u8 * other)
{
    s32 ptr[4];

    (void)self;

    r8u_call_001856cc(ptr, other);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_0049f9f0);
    }
    r8u_call_0017f3d0(ptr[0] + 0xf0,0,0);
    r8u_call_002579ec(ptr);
    return;
}