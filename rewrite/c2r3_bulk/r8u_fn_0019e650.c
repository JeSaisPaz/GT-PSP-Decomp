/* GT PSP EBOOT 0x0019e650 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_0019e4f8[];
extern u8 r8u_code_0019e51c[];
extern u8 r8u_code_0019eb44[];
extern u8 r8u_data_004a0b7c[];
extern u8 r8u_data_004f0820[];

void r8u_fn_0019e650(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f0820,r8u_data_004a0b7c,0x120,r8u_code_0019e4f8,r8u_code_0019eb44,r8u_code_0019e51c);
        return;
    }
    return;
}