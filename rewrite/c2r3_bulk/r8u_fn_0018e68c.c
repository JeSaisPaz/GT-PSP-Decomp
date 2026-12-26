/* GT PSP EBOOT 0x0018e68c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_0018e2f0[];
extern u8 r8u_code_0018e314[];
extern u8 r8u_code_0018ef5c[];
extern u8 r8u_data_004a004c[];
extern u8 r8u_data_004f03b4[];

void r8u_fn_0018e68c(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f03b4,r8u_data_004a004c,0x140,r8u_code_0018e2f0,r8u_code_0018ef5c, r8u_code_0018e314);
        return;
    }
    return;
}