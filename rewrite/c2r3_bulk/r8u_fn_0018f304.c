/* GT PSP EBOOT 0x0018f304 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003304b0(void * p0);
extern void r8u_call_003ec984(void * p0, void * p1, void * p2, void * p3);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_0018f248[];
extern u8 r8u_code_0018f26c[];
extern u8 r8u_code_001900b0[];
extern u8 r8u_data_004a00c0[];
extern u8 r8u_data_004a00cc[];
extern u8 r8u_data_004a00d8[];
extern u8 r8u_data_004a00e0[];
extern u8 r8u_data_004f03d0[];
extern u8 r8u_data_004f03e0[];
extern u8 r8u_data_004f03fc[];
extern u8 r8u_data_004f040c[];
extern u8 r8u_data_004f041c[];
extern u8 r8u_data_004f042c[];
extern u8 r8u_fnaddr_00190230[];
extern u8 r8u_fnaddr_00190274[];
extern const GtPmf r8u_pmf_00488174;
extern const GtPmf r8u_pmf_0048817c;
extern const GtPmf r8u_pmf_00488184;

void r8u_fn_0018f304(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;

    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_0028e114(r8u_data_004f03e0,r8u_data_004a00c0,0x150,r8u_code_0018f248,r8u_code_001900b0, r8u_code_0018f26c);
            r8u_call_003304b0(r8u_data_004f042c);
            r8u_call_00179534(r8u_data_004f03d0,r8u_data_004a00c0,r8u_fnaddr_00190274,r8u_fnaddr_00190230);
            ptr3 = r8u_pmf_00488184;
            r8u_call_003ec984(r8u_data_004f041c,r8u_data_004a00cc,&ptr3,r8u_data_004f03d0);
            ptr2 = r8u_pmf_0048817c;
            r8u_call_003ec984(r8u_data_004f040c,r8u_data_004a00d8,&ptr2,r8u_data_004f03d0);
            ptr = r8u_pmf_00488174;
            r8u_call_003ec984(r8u_data_004f03fc,r8u_data_004a00e0,&ptr,r8u_data_004f03d0);
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f042c);
        return;
    }
    return;
}