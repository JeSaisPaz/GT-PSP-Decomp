/* GT PSP EBOOT 0x00197224 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_pmf.h"

extern u32 r8u_call_00190488(void);
extern void r8u_call_00257930(void *);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_call_003ef968(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_data_004a0600[];
extern u8 r8u_data_004a0610[];
extern u8 r8u_data_004a0620[];
extern u8 r8u_data_004a0630[];
extern u8 r8u_data_004a06ac[];
extern u8 r8u_data_004a06b8[];
extern u8 r8u_data_004a06c4[];
extern u8 r8u_data_00570fd0[];
extern const GtPmf r8u_pmf_004883c0;
extern const GtPmf r8u_pmf_004883c8;
extern const GtPmf r8u_pmf_004883d0;
extern const GtPmf r8u_pmf_004883d8;
extern const GtPmf r8u_pmf_004883e0;
extern const GtPmf r8u_pmf_004883e8;
extern const GtPmf r8u_pmf_004883f0;
extern const GtPmf r8u_pmf_004883f8;
extern const GtPmf r8u_pmf_00488400;
extern const GtPmf r8u_pmf_00488408;
extern const GtPmf r8u_pmf_00488410;
extern const GtPmf r8u_pmf_00488418;

u32 r8u_fn_00197224(R8uV00197224_0 * self)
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

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV00197224_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a06ac,ptr2);
    r8u_vcfn_00197224_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_00190488();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x38))));
    }
    ptr14 = r8u_pmf_00488418;
    ptr13 = r8u_pmf_00488410;
    self->f_38 = tmp;
    r8u_call_003ef968(self,r8u_data_004a0600,&ptr14,&ptr13);
    ptr12 = r8u_pmf_00488408;
    ptr11 = r8u_pmf_00488400;
    r8u_call_003ef968(self,r8u_data_004a0610,&ptr12,&ptr11);
    ptr10 = r8u_pmf_004883f8;
    ptr9 = r8u_pmf_004883f0;
    r8u_call_003ef968(self,r8u_data_004a0620,&ptr10,&ptr9);
    ptr8 = r8u_pmf_004883e8;
    ptr7 = r8u_pmf_004883e0;
    r8u_call_003ef968(self,r8u_data_004a0630,&ptr8,&ptr7);
    ptr6 = r8u_pmf_004883d8;
    ptr5 = r8u_pmf_004883d0;
    r8u_call_003ef968(self,r8u_data_004a06b8,&ptr6,&ptr5);
    ptr4 = r8u_pmf_004883c8;
    ptr3 = r8u_pmf_004883c0;
    return r8u_call_003ef968(self,r8u_data_004a06c4,&ptr4,&ptr3);
}