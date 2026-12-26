/* GT PSP EBOOT 0x00195784 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003304b0(void * p0);
extern void r8u_call_003ef358(void * p0, void * p1, void * p2, void * p3);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_00195688[];
extern u8 r8u_code_001956ac[];
extern u8 r8u_code_00196654[];
extern u8 r8u_data_004a0530[];
extern u8 r8u_data_004a053c[];
extern u8 r8u_data_004f05c0[];
extern u8 r8u_data_004f05d0[];
extern u8 r8u_data_004f05ec[];
extern u8 r8u_data_004f05fc[];
extern u8 r8u_fnaddr_001967d4[];
extern u8 r8u_fnaddr_00196818[];
extern const GtPmf r8u_pmf_0048835c;

void r8u_fn_00195784(s32 value, s32 value2)
{
    GtPmf ptr;

    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_0028e114(r8u_data_004f05d0,r8u_data_004a0530,0x140,r8u_code_00195688,r8u_code_00196654, r8u_code_001956ac);
            r8u_call_003304b0(r8u_data_004f05fc);
            r8u_call_00179534(r8u_data_004f05c0,r8u_data_004a0530,r8u_fnaddr_00196818,r8u_fnaddr_001967d4);
            ptr = r8u_pmf_0048835c;
            r8u_call_003ef358(r8u_data_004f05ec,r8u_data_004a053c,&ptr,r8u_data_004f05c0);
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f05fc);
        return;
    }
    return;
}