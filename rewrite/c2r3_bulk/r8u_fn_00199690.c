/* GT PSP EBOOT 0x00199690 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003f00c0(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_code_00199014[];
extern u8 r8u_code_00199038[];
extern u8 r8u_code_0019a65c[];
extern u8 r8u_data_004a08a0[];
extern u8 r8u_data_004a08ac[];
extern u8 r8u_data_004a08b8[];
extern u8 r8u_data_004a08cc[];
extern u8 r8u_data_004a08dc[];
extern u8 r8u_data_004a08e4[];
extern u8 r8u_data_004a08e8[];
extern u8 r8u_data_004a08ec[];
extern u8 r8u_data_004a08f4[];
extern u8 r8u_data_004f06e8[];
extern u8 r8u_data_004f06f8[];
extern u8 r8u_data_004f0714[];
extern u8 r8u_data_004f0724[];
extern u8 r8u_data_004f0734[];
extern u8 r8u_data_004f0744[];
extern u8 r8u_data_004f0754[];
extern u8 r8u_data_004f0764[];
extern u8 r8u_data_004f0774[];
extern u8 r8u_data_004f0784[];
extern u8 r8u_fnaddr_0019a1e8[];
extern u8 r8u_fnaddr_0019a22c[];
extern const GtPmf r8u_pmf_0048846c;
extern const GtPmf r8u_pmf_00488474;
extern const GtPmf r8u_pmf_0048847c;
extern const GtPmf r8u_pmf_00488484;
extern const GtPmf r8u_pmf_0048848c;
extern const GtPmf r8u_pmf_00488494;
extern const GtPmf r8u_pmf_0048849c;
extern const GtPmf r8u_pmf_004884a4;

void r8u_fn_00199690(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;
    GtPmf ptr4;
    GtPmf ptr5;
    GtPmf ptr6;
    GtPmf ptr7;
    GtPmf ptr8;

    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f06f8,r8u_data_004a08a0,0x170,r8u_code_00199014,r8u_code_0019a65c,r8u_code_00199038) ;
        r8u_call_00179534(r8u_data_004f06e8,r8u_data_004a08a0,r8u_fnaddr_0019a22c,r8u_fnaddr_0019a1e8);
        ptr8 = r8u_pmf_004884a4;
        r8u_call_003f00c0(r8u_data_004f0784,r8u_data_004a08ac,&ptr8,r8u_data_004f06e8);
        ptr7 = r8u_pmf_0048849c;
        r8u_call_003f00c0(r8u_data_004f0774,r8u_data_004a08b8,&ptr7,r8u_data_004f06e8);
        ptr6 = r8u_pmf_00488494;
        r8u_call_003f00c0(r8u_data_004f0764,r8u_data_004a08cc,&ptr6,r8u_data_004f06e8);
        ptr5 = r8u_pmf_0048848c;
        r8u_call_003f00c0(r8u_data_004f0754,r8u_data_004a08dc,&ptr5,r8u_data_004f06e8);
        ptr4 = r8u_pmf_00488484;
        r8u_call_003f00c0(r8u_data_004f0744,r8u_data_004a08e4,&ptr4,r8u_data_004f06e8);
        ptr3 = r8u_pmf_0048847c;
        r8u_call_003f00c0(r8u_data_004f0734,r8u_data_004a08e8,&ptr3,r8u_data_004f06e8);
        ptr2 = r8u_pmf_00488474;
        r8u_call_003f00c0(r8u_data_004f0724,r8u_data_004a08ec,&ptr2,r8u_data_004f06e8);
        ptr = r8u_pmf_0048846c;
        r8u_call_003f00c0(r8u_data_004f0714,r8u_data_004a08f4,&ptr,r8u_data_004f06e8);
    }
    return;
}