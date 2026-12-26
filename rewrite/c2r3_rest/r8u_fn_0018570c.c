/* GT PSP EBOOT 0x0018570c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001856cc(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049f9f0[];

void r8u_fn_0018570c(u8 * self, u8 * other)
{
    GT_PTR32(void) ptr[4];

    (void)self;

    r8u_call_001856cc(ptr, other);
    if (GT_LOAD_P(void, ptr[0]) == 0) {
        r8u_call_00257b7c(r8u_data_0049f9f0);
    }
    *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x1ac) = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x130);
    *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x1b0) = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x134);
    r8u_call_002579ec(ptr);
    return;
}