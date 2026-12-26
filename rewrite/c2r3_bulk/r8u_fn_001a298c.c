/* GT PSP EBOOT 0x001a298c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003304b0(void * p0);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_001a2934[];
extern u8 r8u_code_001a2958[];
extern u8 r8u_code_001a39e8[];
extern u8 r8u_data_004a0f24[];
extern u8 r8u_data_004f0978[];
extern u8 r8u_data_004f0994[];

void r8u_fn_001a298c(s32 value, s32 value2)
{
    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_0028e114(r8u_data_004f0978,r8u_data_004a0f24,0x3c,r8u_code_001a2934,r8u_code_001a39e8, r8u_code_001a2958);
            r8u_call_003304b0(r8u_data_004f0994);
            return;
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f0994);
        return;
    }
    return;
}