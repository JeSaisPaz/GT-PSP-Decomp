/* GT PSP EBOOT 0x00191f54 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_0031c95c(void * p0, void * p1, u32 p2);
extern void r8u_call_003304b0(void * p0);
extern void r8u_call_003ecbd4(void * p0, void * p1, void * p2, void * p3);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_00191c80[];
extern u8 r8u_code_00191ca4[];
extern u8 r8u_code_00195208[];
extern u8 r8u_data_004881c4[];
extern u8 r8u_data_004a02e8[];
extern u8 r8u_data_004a02f4[];
extern u8 r8u_data_004a0300[];
extern u8 r8u_data_004a0314[];
extern u8 r8u_data_004a0328[];
extern u8 r8u_data_004a033c[];
extern u8 r8u_data_004a034c[];
extern u8 r8u_data_004a035c[];
extern u8 r8u_data_004f04f4[];
extern u8 r8u_data_004f0504[];
extern u8 r8u_data_004f0520[];
extern u8 r8u_data_004f0530[];
extern u8 r8u_data_004f0540[];
extern u8 r8u_data_004f0550[];
extern u8 r8u_data_004f0560[];
extern u8 r8u_data_004f0570[];
extern u8 r8u_data_004f0580[];
extern u8 r8u_data_004f0590[];
extern u8 r8u_data_004f0598[];
extern u8 r8u_fnaddr_00193908[];
extern u8 r8u_fnaddr_0019394c[];
extern const GtPmf r8u_pmf_004881f0;
extern const GtPmf r8u_pmf_004881f8;
extern const GtPmf r8u_pmf_00488200;
extern const GtPmf r8u_pmf_00488208;
extern const GtPmf r8u_pmf_00488210;
extern const GtPmf r8u_pmf_00488218;
extern const GtPmf r8u_pmf_00488220;

void r8u_fn_00191f54(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;
    GtPmf ptr4;
    GtPmf ptr5;
    GtPmf ptr6;
    GtPmf ptr7;

    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_003304b0(r8u_data_004f0598);
            r8u_call_0028e114(r8u_data_004f0504,r8u_data_004a02e8,400,r8u_code_00191c80,r8u_code_00195208, r8u_code_00191ca4);
            r8u_call_0031c95c(r8u_data_004f0590,r8u_data_004881c4,4);
            r8u_call_00179534(r8u_data_004f04f4,r8u_data_004a02e8,r8u_fnaddr_0019394c,r8u_fnaddr_00193908);
            ptr7 = r8u_pmf_00488220;
            r8u_call_003ecbd4(r8u_data_004f0580,r8u_data_004a02f4,&ptr7,r8u_data_004f04f4);
            ptr6 = r8u_pmf_00488218;
            r8u_call_003ecbd4(r8u_data_004f0570,r8u_data_004a0300,&ptr6,r8u_data_004f04f4);
            ptr5 = r8u_pmf_00488210;
            r8u_call_003ecbd4(r8u_data_004f0560,r8u_data_004a0314,&ptr5,r8u_data_004f04f4);
            ptr4 = r8u_pmf_00488208;
            r8u_call_003ecbd4(r8u_data_004f0550,r8u_data_004a0328,&ptr4,r8u_data_004f04f4);
            ptr3 = r8u_pmf_00488200;
            r8u_call_003ecbd4(r8u_data_004f0540,r8u_data_004a033c,&ptr3,r8u_data_004f04f4);
            ptr2 = r8u_pmf_004881f8;
            r8u_call_003ecbd4(r8u_data_004f0530,r8u_data_004a034c,&ptr2,r8u_data_004f04f4);
            ptr = r8u_pmf_004881f0;
            r8u_call_003ecbd4(r8u_data_004f0520,r8u_data_004a035c,&ptr,r8u_data_004f04f4);
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f0598);
        return;
    }
    return;
}