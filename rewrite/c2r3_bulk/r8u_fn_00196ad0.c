/* GT PSP EBOOT 0x00196ad0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003ef490(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_code_00196900[];
extern u8 r8u_code_00196924[];
extern u8 r8u_code_00197490[];
extern u8 r8u_data_004a05f4[];
extern u8 r8u_data_004a0600[];
extern u8 r8u_data_004a0610[];
extern u8 r8u_data_004a0620[];
extern u8 r8u_data_004a0630[];
extern u8 r8u_data_004a0644[];
extern u8 r8u_data_004a0650[];
extern u8 r8u_data_004f0624[];
extern u8 r8u_data_004f0634[];
extern u8 r8u_data_004f0650[];
extern u8 r8u_data_004f0660[];
extern u8 r8u_data_004f0670[];
extern u8 r8u_data_004f0680[];
extern u8 r8u_data_004f0690[];
extern u8 r8u_data_004f06a0[];
extern u8 r8u_fnaddr_001971c0[];
extern u8 r8u_fnaddr_00197204[];
extern const GtPmf r8u_pmf_00488380;
extern const GtPmf r8u_pmf_00488388;
extern const GtPmf r8u_pmf_00488390;
extern const GtPmf r8u_pmf_00488398;
extern const GtPmf r8u_pmf_004883a0;
extern const GtPmf r8u_pmf_004883a8;

void r8u_fn_00196ad0(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;
    GtPmf ptr4;
    GtPmf ptr5;
    GtPmf ptr6;

    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f0634,r8u_data_004a05f4,0x130,r8u_code_00196900,r8u_code_00197490, r8u_code_00196924);
        r8u_call_00179534(r8u_data_004f0624,r8u_data_004a05f4,r8u_fnaddr_00197204,r8u_fnaddr_001971c0);
        ptr6 = r8u_pmf_004883a8;
        r8u_call_003ef490(r8u_data_004f06a0,r8u_data_004a0600,&ptr6,r8u_data_004f0624);
        ptr5 = r8u_pmf_004883a0;
        r8u_call_003ef490(r8u_data_004f0690,r8u_data_004a0610,&ptr5,r8u_data_004f0624);
        ptr4 = r8u_pmf_00488398;
        r8u_call_003ef490(r8u_data_004f0680,r8u_data_004a0620,&ptr4,r8u_data_004f0624);
        ptr3 = r8u_pmf_00488390;
        r8u_call_003ef490(r8u_data_004f0670,r8u_data_004a0630,&ptr3,r8u_data_004f0624);
        ptr2 = r8u_pmf_00488388;
        r8u_call_003ef490(r8u_data_004f0660,r8u_data_004a0644,&ptr2,r8u_data_004f0624);
        ptr = r8u_pmf_00488380;
        r8u_call_003ef490(r8u_data_004f0650,r8u_data_004a0650,&ptr,r8u_data_004f0624);
    }
    return;
}