/* GT PSP EBOOT 0x001a0648 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_pmf.h"

extern u32 r8u_call_0019e4e4(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_call_00383108(void * p0, void * p1, void * p2);
extern void r8u_call_003838e8(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_00386004(void * p0, void * p1, void * p2);
extern void r8u_call_003e2154(void * p0, void * p1, u32 p2, void * p3);
extern void r8u_call_003f1e10(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_003f1f8c(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_003f2108(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_data_004a0c28[];
extern u8 r8u_data_004a0c38[];
extern u8 r8u_data_004a0c74[];
extern u8 r8u_data_004a0c8c[];
extern u8 r8u_data_004a0ca0[];
extern u8 r8u_data_004a0cb4[];
extern u8 r8u_data_004a0ccc[];
extern u8 r8u_data_004a0ce0[];
extern u8 r8u_data_004a0d28[];
extern u8 r8u_data_004a0dfc[];
extern u8 r8u_data_004a0e08[];
extern u8 r8u_data_004a0e1c[];
extern u8 r8u_data_004a0e2c[];
extern u8 r8u_data_004a0e3c[];
extern u8 r8u_data_004a0e4c[];
extern u8 r8u_data_004a0e60[];
extern u8 r8u_data_004a0e68[];
extern u8 r8u_data_004a0e70[];
extern u8 r8u_data_004a0e7c[];
extern u8 r8u_data_004a0e88[];
extern u8 r8u_data_004a0e98[];
extern u8 r8u_data_004a0eb0[];
extern u8 r8u_data_004a0ec8[];
extern u8 r8u_data_004a0ed8[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_004f2f24[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_0019eb94[];
extern u8 r8u_fnaddr_0019eb9c[];
extern u8 r8u_fnaddr_0019eba4[];
extern u8 r8u_fnaddr_0019f24c[];
extern u8 r8u_fnaddr_0019f58c[];
extern u8 r8u_fnaddr_0019f61c[];
extern u8 r8u_fnaddr_0019ff54[];
extern u8 r8u_fnaddr_0019ffec[];
extern u8 r8u_fnaddr_001a015c[];
extern u8 r8u_fnaddr_001a03e8[];
extern u8 r8u_fnaddr_001a04f0[];
extern u8 r8u_fnaddr_001a0d6c[];
extern u8 r8u_fnaddr_001a13b0[];
extern u8 r8u_fnaddr_001a1d40[];
extern const GtPmf r8u_pmf_00488628;
extern const GtPmf r8u_pmf_00488630;
extern const GtPmf r8u_pmf_00488638;
extern const GtPmf r8u_pmf_00488640;
extern const GtPmf r8u_pmf_00488648;
extern const GtPmf r8u_pmf_00488650;
extern const GtPmf r8u_pmf_00488658;
extern const GtPmf r8u_pmf_00488660;
extern const GtPmf r8u_pmf_00488668;
extern const GtPmf r8u_pmf_00488670;
extern const GtPmf r8u_pmf_00488678;
extern const GtPmf r8u_pmf_00488680;
extern const GtPmf r8u_pmf_00488688;
extern const GtPmf r8u_pmf_00488690;
extern const GtPmf r8u_pmf_00488698;
extern const GtPmf r8u_pmf_004886a0;

u32 r8u_fn_001a0648(R8uV001a0648_0 * self)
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
    GtPmf ptr16;
    GtPmf ptr17;
    GtPmf ptr18;

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV001a0648_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a0d28,ptr2);
    r8u_vcfn_001a0648_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_0019e4e4();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_fnaddr_001a1d40);
    r8u_call_00386004(self,r8u_data_004f2f24,r8u_fnaddr_0019f61c);
    r8u_call_00383108(self,r8u_data_004a0dfc,r8u_fnaddr_0019f58c);
    r8u_call_00383108(self,r8u_data_004a0e08,r8u_fnaddr_0019ff54);
    r8u_call_003838e8(self,r8u_data_004a0e1c,r8u_fnaddr_0019ff54, r8u_fnaddr_0019f58c);
    ptr18 = r8u_pmf_004886a0;
    ptr17 = r8u_pmf_00488698;
    r8u_call_003f1e10(self,r8u_data_004a0ccc,&ptr18,&ptr17);
    ptr16 = r8u_pmf_00488690;
    ptr15 = r8u_pmf_00488688;
    r8u_call_003f2108(self,r8u_data_004a0c28,&ptr16,&ptr15);
    ptr14 = r8u_pmf_00488680;
    ptr13 = r8u_pmf_00488678;
    r8u_call_003f1e10(self,r8u_data_004a0c74,&ptr14,&ptr13);
    ptr12 = r8u_pmf_00488670;
    ptr11 = r8u_pmf_00488668;
    r8u_call_003f1e10(self,r8u_data_004a0c8c,&ptr12,&ptr11);
    ptr10 = r8u_pmf_00488660;
    ptr9 = r8u_pmf_00488658;
    r8u_call_003f1e10(self,r8u_data_004a0ca0,&ptr10,&ptr9);
    ptr8 = r8u_pmf_00488650;
    ptr7 = r8u_pmf_00488648;
    r8u_call_003f1e10(self,r8u_data_004a0cb4,&ptr8,&ptr7);
    ptr6 = r8u_pmf_00488640;
    ptr5 = r8u_pmf_00488638;
    r8u_call_003f1f8c(self,r8u_data_004a0c38,&ptr6,&ptr5);
    ptr4 = r8u_pmf_00488630;
    ptr3 = r8u_pmf_00488628;
    r8u_call_003f1e10(self,r8u_data_004a0ce0,&ptr4,&ptr3);
    r8u_call_00383108(self,r8u_data_004a0e2c,r8u_fnaddr_0019ff54);
    r8u_call_00383108(self,r8u_data_004a0e3c,r8u_fnaddr_0019f58c);
    r8u_call_00383108(self,r8u_data_004a0e4c,r8u_fnaddr_001a015c);
    r8u_call_00383108(self,r8u_data_004a0e60,r8u_fnaddr_0019eb94);
    r8u_call_00383108(self,r8u_data_004a0e68,r8u_fnaddr_0019eb9c);
    r8u_call_00383108(self,r8u_data_004a0e70,r8u_fnaddr_0019eba4);
    r8u_call_00383108(self,r8u_data_004a0e7c,r8u_fnaddr_0019ffec);
    r8u_call_00383108(self,r8u_data_004a0e88,r8u_fnaddr_001a0d6c);
    r8u_call_003e2154(self,r8u_data_004a0e98,0,r8u_fnaddr_0019f24c);
    r8u_call_00383108(self,r8u_data_004a0eb0,r8u_fnaddr_001a13b0);
    r8u_call_00383108(self,r8u_data_004a0ec8,r8u_fnaddr_001a03e8);
    return r8u_call_00383108(self,r8u_data_004a0ed8,r8u_fnaddr_001a04f0);
}