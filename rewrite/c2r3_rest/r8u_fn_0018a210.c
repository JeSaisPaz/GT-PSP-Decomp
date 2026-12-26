/* GT PSP EBOOT 0x0018a210 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018a170(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_0049fcb8[];

void r8u_fn_0018a210(u8 * self, u8 * other)
{
    GT_PTR32(void) ptr[4];

    (void)self;

    r8u_call_0018a170(ptr, other);
    if (GT_LOAD_P(void, ptr[0]) == 0) {
        r8u_call_00257b7c(r8u_data_0049fcb8);
    }
    *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x1ec) = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x170);
    *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x1f0) = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x174);
    r8u_call_002579ec(ptr);
    return;
}