/* GT PSP EBOOT 0x00191188 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_003eca6c(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_code_00190fa4[];
extern u8 r8u_code_00190fc8[];
extern u8 r8u_code_00191894[];
extern u8 r8u_data_004a0210[];
extern u8 r8u_data_004a0220[];
extern u8 r8u_data_004a022c[];
extern u8 r8u_data_004a023c[];
extern u8 r8u_data_004f0498[];
extern u8 r8u_data_004f04a8[];
extern u8 r8u_data_004f04c4[];
extern u8 r8u_data_004f04d4[];
extern u8 r8u_data_004f04e4[];
extern u8 r8u_fnaddr_00191a14[];
extern u8 r8u_fnaddr_00191a58[];
extern const GtPmf r8u_pmf_004881a4;
extern const GtPmf r8u_pmf_004881ac;
extern const GtPmf r8u_pmf_004881b4;

void r8u_fn_00191188(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;

    if ((value == 1) && (value2 == 0xffff)) {
        r8u_call_0028e114(r8u_data_004f04a8,r8u_data_004a0210,0x130,r8u_code_00190fa4,r8u_code_00191894, r8u_code_00190fc8);
        r8u_call_00179534(r8u_data_004f0498,r8u_data_004a0210,r8u_fnaddr_00191a58,r8u_fnaddr_00191a14);
        ptr3 = r8u_pmf_004881b4;
        r8u_call_003eca6c(r8u_data_004f04e4,r8u_data_004a0220,&ptr3,r8u_data_004f0498);
        ptr2 = r8u_pmf_004881ac;
        r8u_call_003eca6c(r8u_data_004f04d4,r8u_data_004a022c,&ptr2,r8u_data_004f0498);
        ptr = r8u_pmf_004881a4;
        r8u_call_003eca6c(r8u_data_004f04c4,r8u_data_004a023c,&ptr,r8u_data_004f0498);
    }
    return;
}