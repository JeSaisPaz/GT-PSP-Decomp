/* GT PSP EBOOT 0x00198254 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_00198240[];
extern u8 r8u_code_00198650[];
extern u8 r8u_data_004a07c4[];
extern u8 r8u_data_004f06cc[];
extern u8 r8u_fnaddr_0019821c[];

void r8u_fn_00198254(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f06cc,r8u_data_004a07c4,0x2c,r8u_fnaddr_0019821c,r8u_code_00198650,r8u_code_00198240 );
        return;
    }
    return;
}