/* GT PSP EBOOT 0x001904cc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003304b0(void * p0);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_0019049c[];
extern u8 r8u_code_001904c0[];
extern u8 r8u_code_00190f84[];
extern u8 r8u_data_004a0180[];
extern u8 r8u_data_004f0454[];
extern u8 r8u_data_004f0470[];

void r8u_fn_001904cc(s32 value, s32 value2)
{
    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_0028e114(r8u_data_004f0454,r8u_data_004a0180,0x120,r8u_code_0019049c,r8u_code_00190f84, r8u_code_001904c0);
            r8u_call_003304b0(r8u_data_004f0470);
            return;
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f0470);
        return;
    }
    return;
}