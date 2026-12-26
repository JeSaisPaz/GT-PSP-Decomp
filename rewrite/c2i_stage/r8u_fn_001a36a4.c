/* GT PSP EBOOT 0x001a36a4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_pmf.h"

extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_00272a94(void);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00383108(void * p0, void * p1, void * p2);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_00386004(void * p0, void * p1, void * p2);
extern void r8u_call_003f3f14(void * p0, void * p1, void * p2, u32 p3);
extern void r8u_call_003f4080(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_003f41fc(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_code_001a39f4[];
extern u8 r8u_data_004a0f8c[];
extern u8 r8u_data_004a0f9c[];
extern u8 r8u_data_004a0fac[];
extern u8 r8u_data_004a0ff0[];
extern u8 r8u_data_004a0ff8[];
extern u8 r8u_data_004a1000[];
extern u8 r8u_data_004a1008[];
extern u8 r8u_data_004a1014[];
extern u8 r8u_data_004a101c[];
extern u8 r8u_data_004a1030[];
extern u8 r8u_data_004a1040[];
extern u8 r8u_data_004a1054[];
extern u8 r8u_data_004a1064[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_004f2f24[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_001a2964[];
extern u8 r8u_fnaddr_001a2e24[];
extern u8 r8u_fnaddr_001a3c00[];
extern u8 r8u_fnaddr_001a3e7c[];
extern u8 r8u_fnaddr_001a3efc[];
extern u8 r8u_fnaddr_001a4144[];
extern const GtPmf r8u_pmf_004886e4;
extern const GtPmf r8u_pmf_004886ec;
extern const GtPmf r8u_pmf_004886f4;
extern const GtPmf r8u_pmf_004886fc;
extern const GtPmf r8u_pmf_00488704;
extern const GtPmf r8u_pmf_0048870c;
extern const GtPmf r8u_pmf_00488714;
extern const GtPmf r8u_pmf_0048871c;
extern const GtPmf r8u_pmf_00488724;
extern const GtPmf r8u_pmf_0048872c;
extern const GtPmf r8u_pmf_00488734;
extern const GtPmf r8u_pmf_0048873c;
extern const GtPmf r8u_pmf_00488744;

void r8u_fn_001a36a4(R8uV001a36a4_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * tmp3 = 0;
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
    GtPmf ptr15;

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV001a36a4_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a0f8c,ptr2);
    r8u_vcfn_001a36a4_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_00272a94();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_code_001a39f4);
    r8u_call_00386004(self,r8u_data_004f2f24,r8u_fnaddr_001a2e24);
    r8u_call_00383108(self,r8u_data_004a0f9c,r8u_fnaddr_001a3c00);
    r8u_call_00383108(self,r8u_data_004a0fac,r8u_fnaddr_001a4144);
    r8u_call_00383108(self,r8u_data_004a0ff0,r8u_fnaddr_001a3efc);
    r8u_call_00383108(self,r8u_data_004a0ff8,r8u_fnaddr_001a3e7c);
    r8u_call_00383108(self,r8u_data_004a1000,r8u_fnaddr_001a2964);
    ptr15 = r8u_pmf_00488744;
    ptr14 = r8u_pmf_0048873c;
    r8u_call_003f41fc(self,r8u_data_004a1008,&ptr15,&ptr14);
    ptr13 = r8u_pmf_00488734;
    ptr12 = r8u_pmf_0048872c;
    r8u_call_003f41fc(self,r8u_data_004a1014,&ptr13,&ptr12);
    ptr11 = r8u_pmf_00488724;
    ptr10 = r8u_pmf_0048871c;
    r8u_call_003f4080(self,r8u_data_004a101c,&ptr11,&ptr10);
    ptr9 = r8u_pmf_00488714;
    ptr8 = r8u_pmf_0048870c;
    r8u_call_003f4080(self,r8u_data_004a1030,&ptr9,&ptr8);
    ptr7 = r8u_pmf_00488704;
    ptr6 = r8u_pmf_004886fc;
    r8u_call_003f4080(self,r8u_data_004a1040,&ptr7,&ptr6);
    ptr5 = r8u_pmf_004886f4;
    ptr4 = r8u_pmf_004886ec;
    r8u_call_003f4080(self,r8u_data_004a1054,&ptr5,&ptr4);
    ptr3 = r8u_pmf_004886e4;
    r8u_call_003f3f14(self,r8u_data_004a1064,&ptr3,0);
    return;
}