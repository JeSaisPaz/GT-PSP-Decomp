/* GT PSP EBOOT 0x0019dafc - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_pmf.h"

extern u32 r8u_call_001d4374(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_003838e8(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_003f0b20(void * p0, void * p1, void * p2);
extern void r8u_call_003f108c(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a0a5c[];
extern u8 r8u_data_004a0a68[];
extern u8 r8u_data_004a0ae0[];
extern u8 r8u_data_004a0b0c[];
extern u8 r8u_data_004a0b1c[];
extern u8 r8u_data_004a0b2c[];
extern u8 r8u_data_004a0b38[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_0019cf88[];
extern u8 r8u_fnaddr_0019d084[];
extern u8 r8u_fnaddr_0019dec8[];
extern const GtPmf r8u_pmf_00488538;
extern const GtPmf r8u_pmf_00488540;
extern const GtPmf r8u_pmf_00488548;
extern const GtPmf r8u_pmf_00488550;

void r8u_fn_0019dafc(R8uV0019dafc_0 * self)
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

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV0019dafc_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a0ae0,ptr2);
    r8u_vcfn_0019dafc_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_001d4374();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_fnaddr_0019dec8);
    r8u_call_003838e8(self,r8u_data_004a0a5c,r8u_fnaddr_0019cf88, r8u_fnaddr_0019cf88);
    r8u_call_003838e8(self,r8u_data_004a0a68,r8u_fnaddr_0019d084, r8u_fnaddr_0019d084);
    ptr6 = r8u_pmf_00488550;
    r8u_call_003f0b20(self,r8u_data_004a0b0c,&ptr6);
    ptr5 = r8u_pmf_00488548;
    r8u_call_003f108c(self,r8u_data_004a0b1c,&ptr5);
    ptr4 = r8u_pmf_00488540;
    r8u_call_003f0b20(self,r8u_data_004a0b2c,&ptr4);
    ptr3 = r8u_pmf_00488538;
    r8u_call_003f108c(self,r8u_data_004a0b38,&ptr3);
    return;
}