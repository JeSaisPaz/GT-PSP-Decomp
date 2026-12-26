/* GT PSP EBOOT 0x0018dbd8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_0018dae0[];
extern u8 r8u_code_0018db04[];
extern u8 r8u_code_0018e2d0[];
extern u8 r8u_data_0049ffd4[];
extern u8 r8u_data_004f0398[];

void r8u_fn_0018dbd8(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f0398,r8u_data_0049ffd4,0xa4,r8u_code_0018dae0,r8u_code_0018e2d0, r8u_code_0018db04);
        return;
    }
    return;
}