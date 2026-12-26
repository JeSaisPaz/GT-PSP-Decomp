/* GT PSP EBOOT 0x001a73ec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00177b18(u32 p0, u32 p1);
extern void r8u_call_001a7370(void * p0, void * p1);
extern u32 r8u_call_001d1b30(void);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a73ec(u8 * self, u8 * other)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    GT_PTR32(void) ptr[4];

    (void)self;

    r8u_call_001a7370(ptr, other);
    if (GT_LOAD_P(void, ptr[0]) == 0) {
        r8u_call_00257b7c(r8u_data_004a10c4);
    }
    tmp2 = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x14);
    tmp = r8u_call_001d1b30();
    r8u_call_00177b18(tmp2,tmp);
    r8u_call_002579ec(ptr);
    return;
}