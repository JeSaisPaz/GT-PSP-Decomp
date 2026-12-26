/* GT PSP EBOOT 0x001a75d8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00177b68(u32 p0);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a75d8(u32 value, u32 value2, s32 value3)
{
    GT_PTR32(void) ptr[4];

    (void)value;

    if (value3 == 0) {
        r8u_call_001a7370(ptr, value2);
        if (GT_LOAD_P(void, ptr[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        r8u_call_00177b68(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x14));
        r8u_call_002579ec(ptr);
    }
    return;
}