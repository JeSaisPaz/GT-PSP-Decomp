/* GT PSP EBOOT 0x00189abc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_00189824[];
extern u8 r8u_code_00189848[];
extern u8 r8u_code_0018c5c0[];
extern u8 r8u_data_0049fc84[];
extern u8 r8u_data_004f034c[];
extern u8 r8u_data_004f035c[];
extern u8 r8u_fnaddr_0018bfc8[];
extern u8 r8u_fnaddr_0018c9fc[];

void r8u_fn_00189abc(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f035c,r8u_data_0049fc84,0x4d0,r8u_code_00189824,r8u_code_0018c5c0, r8u_code_00189848);
        r8u_call_00179534(r8u_data_004f034c,r8u_data_0049fc84,r8u_fnaddr_0018c9fc,r8u_fnaddr_0018bfc8);
        return;
    }
    return;
}