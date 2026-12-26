/* GT PSP EBOOT 0x001978f0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern u8 r8u_code_001978c0[];
extern u8 r8u_code_001978e4[];
extern u8 r8u_code_00198204[];
extern u8 r8u_data_004a06d0[];
extern u8 r8u_data_004f06b0[];

void r8u_fn_001978f0(s32 value, s32 value2)
{
    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f06b0,r8u_data_004a06d0,0x48,r8u_code_001978c0,r8u_code_00198204, r8u_code_001978e4);
        return;
    }
    return;
}