/* GT PSP EBOOT 0x0019ec00 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00179534(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0028e114(void * p0, void * p1, u32 p2, void * p3, void * p4, void * p5);
extern void r8u_call_0031c95c(void * p0, void * p1, u32 p2);
extern void r8u_call_003304b0(void * p0);
extern void r8u_call_003f1ac0(void * p0, void * p1, void * p2, void * p3);
extern void sceKernelDeleteLwMutex(void * p0);
extern u8 r8u_code_0019eb64[];
extern u8 r8u_code_0019eb88[];
extern u8 r8u_code_001a0ad8[];
extern u8 r8u_data_0048855c[];
extern u8 r8u_data_004a0bfc[];
extern u8 r8u_data_004a0c08[];
extern u8 r8u_data_004a0c14[];
extern u8 r8u_data_004a0c28[];
extern u8 r8u_data_004a0c38[];
extern u8 r8u_data_004a0c4c[];
extern u8 r8u_data_004a0c50[];
extern u8 r8u_data_004a0c58[];
extern u8 r8u_data_004a0c6c[];
extern u8 r8u_data_004a0c74[];
extern u8 r8u_data_004a0c8c[];
extern u8 r8u_data_004a0ca0[];
extern u8 r8u_data_004a0cb4[];
extern u8 r8u_data_004a0ccc[];
extern u8 r8u_data_004a0ce0[];
extern u8 r8u_data_004f083c[];
extern u8 r8u_data_004f084c[];
extern u8 r8u_data_004f0868[];
extern u8 r8u_data_004f0878[];
extern u8 r8u_data_004f0888[];
extern u8 r8u_data_004f0898[];
extern u8 r8u_data_004f08a8[];
extern u8 r8u_data_004f08b8[];
extern u8 r8u_data_004f08c8[];
extern u8 r8u_data_004f08d8[];
extern u8 r8u_data_004f08e8[];
extern u8 r8u_data_004f08f8[];
extern u8 r8u_data_004f0908[];
extern u8 r8u_data_004f0918[];
extern u8 r8u_data_004f0928[];
extern u8 r8u_data_004f0938[];
extern u8 r8u_data_004f0948[];
extern u8 r8u_data_004f0950[];
extern u8 r8u_fnaddr_001a0c58[];
extern u8 r8u_fnaddr_001a0c9c[];
extern const GtPmf r8u_pmf_00488580;
extern const GtPmf r8u_pmf_00488588;
extern const GtPmf r8u_pmf_00488590;
extern const GtPmf r8u_pmf_00488598;
extern const GtPmf r8u_pmf_004885a0;
extern const GtPmf r8u_pmf_004885a8;
extern const GtPmf r8u_pmf_004885b0;
extern const GtPmf r8u_pmf_004885b8;
extern const GtPmf r8u_pmf_004885c0;
extern const GtPmf r8u_pmf_004885c8;
extern const GtPmf r8u_pmf_004885d0;
extern const GtPmf r8u_pmf_004885d8;
extern const GtPmf r8u_pmf_004885e0;
extern const GtPmf r8u_pmf_004885e8;

void r8u_fn_0019ec00(s32 value, s32 value2)
{
    GtPmf ptr;
    GtPmf ptr2;
    GtPmf ptr3;
    GtPmf ptr4;
    GtPmf ptr5;
    GtPmf ptr6;
    GtPmf ptr7;
    GtPmf ptr8;
    GtPmf ptr9;
    GtPmf ptr10;
    GtPmf ptr11;
    GtPmf ptr12;
    GtPmf ptr13;
    GtPmf ptr14;

    if (value == 1) {
        if (value2 == 0xffff) {
            r8u_call_003304b0(r8u_data_004f0950);
            r8u_call_0031c95c(r8u_data_004f0948,r8u_data_0048855c,3);
            r8u_call_0028e114(r8u_data_004f084c,r8u_data_004a0bfc,400,r8u_code_0019eb64,r8u_code_001a0ad8, r8u_code_0019eb88);
            r8u_call_00179534(r8u_data_004f083c,r8u_data_004a0bfc,r8u_fnaddr_001a0c9c,r8u_fnaddr_001a0c58);
            ptr14 = r8u_pmf_004885e8;
            r8u_call_003f1ac0(r8u_data_004f0938,r8u_data_004a0c08,&ptr14,r8u_data_004f083c);
            ptr13 = r8u_pmf_004885e0;
            r8u_call_003f1ac0(r8u_data_004f0928,r8u_data_004a0c14,&ptr13,r8u_data_004f083c);
            ptr12 = r8u_pmf_004885d8;
            r8u_call_003f1ac0(r8u_data_004f0918,r8u_data_004a0c28,&ptr12,r8u_data_004f083c);
            ptr11 = r8u_pmf_004885d0;
            r8u_call_003f1ac0(r8u_data_004f0908,r8u_data_004a0c38,&ptr11,r8u_data_004f083c);
            ptr10 = r8u_pmf_004885c8;
            r8u_call_003f1ac0(r8u_data_004f08f8,r8u_data_004a0c4c,&ptr10,r8u_data_004f083c);
            ptr9 = r8u_pmf_004885c0;
            r8u_call_003f1ac0(r8u_data_004f08e8,r8u_data_004a0c50,&ptr9,r8u_data_004f083c);
            ptr8 = r8u_pmf_004885b8;
            r8u_call_003f1ac0(r8u_data_004f08d8,r8u_data_004a0c58,&ptr8,r8u_data_004f083c);
            ptr7 = r8u_pmf_004885b0;
            r8u_call_003f1ac0(r8u_data_004f08c8,r8u_data_004a0c6c,&ptr7,r8u_data_004f083c);
            ptr6 = r8u_pmf_004885a8;
            r8u_call_003f1ac0(r8u_data_004f08b8,r8u_data_004a0c74,&ptr6,r8u_data_004f083c);
            ptr5 = r8u_pmf_004885a0;
            r8u_call_003f1ac0(r8u_data_004f08a8,r8u_data_004a0c8c,&ptr5,r8u_data_004f083c);
            ptr4 = r8u_pmf_00488598;
            r8u_call_003f1ac0(r8u_data_004f0898,r8u_data_004a0ca0,&ptr4,r8u_data_004f083c);
            ptr3 = r8u_pmf_00488590;
            r8u_call_003f1ac0(r8u_data_004f0888,r8u_data_004a0cb4,&ptr3,r8u_data_004f083c);
            ptr2 = r8u_pmf_00488588;
            r8u_call_003f1ac0(r8u_data_004f0878,r8u_data_004a0ccc,&ptr2,r8u_data_004f083c);
            ptr = r8u_pmf_00488580;
            r8u_call_003f1ac0(r8u_data_004f0868,r8u_data_004a0ce0,&ptr,r8u_data_004f083c);
        }
    }  else if ((value == 0) && (value2 == 0xffff)) {
        sceKernelDeleteLwMutex(r8u_data_004f0950);
        return;
    }
    return;
}