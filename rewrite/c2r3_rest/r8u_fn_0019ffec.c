/* GT PSP EBOOT 0x0019ffec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019f54c(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a0d28[];

void r8u_fn_0019ffec(void * self, u8 * other)
{
    u32 tmp = 0;
    GT_PTR32(void) ptr[3];

    r8u_call_0019f54c(ptr, other);
    if (GT_LOAD_P(void, ptr[0]) == 0) {
        r8u_call_00257b7c(r8u_data_004a0d28);
    }
    r8u_call_00281b1c(&tmp,(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x138) & 0x3ff) >> 9);
    if ((void *)self != (void *)&tmp) {
        r8u_call_00257ad8(self,tmp);
    }
    r8u_call_002579ec(&tmp);
    r8u_call_002579ec(ptr);
    return;
}