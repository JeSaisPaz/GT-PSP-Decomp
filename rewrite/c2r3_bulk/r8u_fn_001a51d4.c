/* GT PSP EBOOT 0x001a51d4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003304b0(void * p0);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_001a48e8[];
extern u8 r8u_code_001aee88[];
extern u8 r8u_data_004a1070[];
extern u8 r8u_data_004f09c0[];
extern u8 r8u_data_004f09dc[];
extern u8 r8u_data_004f0a04[];
extern u8 r8u_data_004f0a2c[];
extern u8 r8u_data_004f0a54[];
extern u8 r8u_data_004f0a7c[];
extern u8 r8u_data_004f0aa4[];
extern u8 r8u_data_004f0acc[];
extern u8 r8u_fnaddr_001a48c4[];

void r8u_fn_001a51d4(s32 value, s32 value2)
{
    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_003304b0(r8u_data_004f0acc);
            r8u_call_003304b0(r8u_data_004f0aa4);
            r8u_call_003304b0(r8u_data_004f0a7c);
            r8u_call_003304b0(r8u_data_004f0a54);
            r8u_call_003304b0(r8u_data_004f0a2c);
            r8u_call_003304b0(r8u_data_004f0a04);
            r8u_call_003304b0(r8u_data_004f09dc);
            r8u_call_0028e114(r8u_data_004f09c0,r8u_data_004a1070,0x180,r8u_fnaddr_001a48c4,r8u_code_001aee88, r8u_code_001a48e8);
            return;
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f09dc);
        sceKernelDeleteLwMutex(r8u_data_004f0a04);
        sceKernelDeleteLwMutex(r8u_data_004f0a2c);
        sceKernelDeleteLwMutex(r8u_data_004f0a54);
        sceKernelDeleteLwMutex(r8u_data_004f0a7c);
        sceKernelDeleteLwMutex(r8u_data_004f0aa4);
        sceKernelDeleteLwMutex(r8u_data_004f0acc);
        return;
    }
    return;
}