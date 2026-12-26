/* GT PSP EBOOT 0x0019b5cc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a096c[];

void r8u_fn_0019b5cc(void * self, u32 value2, s32 value3)
{
    u32 tmp = 0;
    GT_PTR32(void) ptr[3];

    if (value3 == 0) {
        r8u_call_00199d60(ptr, value2);
        if (GT_LOAD_P(void, ptr[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a096c);
        }
        r8u_call_00281b1c(&tmp,(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0x13c) & 0x1f) >> 4);
        if ((void *)self != (void *)&tmp) {
            r8u_call_00257ad8(self,tmp);
        }
        r8u_call_002579ec(&tmp);
        r8u_call_002579ec(ptr);
    }
    return;
}