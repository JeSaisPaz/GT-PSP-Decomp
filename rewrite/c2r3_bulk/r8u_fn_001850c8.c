/* GT PSP EBOOT 0x001850c8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003ebd08(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_code_00184eec[];
extern u8 r8u_code_00184f10[];
extern u8 r8u_code_001860c0[];
extern u8 r8u_data_0049f970[];
extern u8 r8u_data_0049f97c[];
extern u8 r8u_data_0049f990[];
extern u8 r8u_data_0049f994[];
extern u8 r8u_data_0049f99c[];
extern u8 r8u_data_0049f9a4[];
extern u8 r8u_data_004f02d0[];
extern u8 r8u_data_004f02e0[];
extern u8 r8u_data_004f02fc[];
extern u8 r8u_data_004f030c[];
extern u8 r8u_data_004f031c[];
extern u8 r8u_data_004f032c[];
extern u8 r8u_data_004f033c[];
extern u8 r8u_fnaddr_00186acc[];
extern u8 r8u_fnaddr_00186b10[];
extern const GtPmf r8u_pmf_004880d0;
extern const GtPmf r8u_pmf_004880d8;
extern const GtPmf r8u_pmf_004880e0;
extern const GtPmf r8u_pmf_004880e8;
extern const GtPmf r8u_pmf_004880f0;

void r8u_fn_001850c8(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;
    GtPmf ptr4;
    GtPmf ptr5;

    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f02e0,r8u_data_0049f970,0x200,r8u_code_00184eec,r8u_code_001860c0,r8u_code_00184f10) ;
        r8u_call_00179534(r8u_data_004f02d0,r8u_data_0049f970,r8u_fnaddr_00186b10,r8u_fnaddr_00186acc);
        ptr5 = r8u_pmf_004880f0;
        r8u_call_003ebd08(r8u_data_004f033c,r8u_data_0049f97c,&ptr5,r8u_data_004f02d0);
        ptr4 = r8u_pmf_004880e8;
        r8u_call_003ebd08(r8u_data_004f032c,r8u_data_0049f990,&ptr4,r8u_data_004f02d0);
        ptr3 = r8u_pmf_004880e0;
        r8u_call_003ebd08(r8u_data_004f031c,r8u_data_0049f994,&ptr3,r8u_data_004f02d0);
        ptr2 = r8u_pmf_004880d8;
        r8u_call_003ebd08(r8u_data_004f030c,r8u_data_0049f99c,&ptr2,r8u_data_004f02d0);
        ptr = r8u_pmf_004880d0;
        r8u_call_003ebd08(r8u_data_004f02fc,r8u_data_0049f9a4,&ptr,r8u_data_004f02d0);
    }
    return;
}