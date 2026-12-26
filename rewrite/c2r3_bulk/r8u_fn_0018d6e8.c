/* GT PSP EBOOT 0x0018d6e8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_0018d604[];
extern u8 r8u_code_0018d628[];
extern u8 r8u_code_0018d85c[];
extern u8 r8u_data_0049ff64[];
extern u8 r8u_data_004f037c[];

void r8u_fn_0018d6e8(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f037c,r8u_data_0049ff64,0x1c,r8u_code_0018d604,r8u_code_0018d85c,r8u_code_0018d628) ;
        return;
    }
    return;
}