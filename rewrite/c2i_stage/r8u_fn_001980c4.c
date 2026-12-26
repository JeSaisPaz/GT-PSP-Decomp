/* GT PSP EBOOT 0x001980c4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_pmf.h"

extern u32 r8u_call_0016fb48(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_00386004(void * p0, void * p1, void * p2);
extern u32 r8u_call_003effc4(void * p0, void * p1, void * p2, void * p3);
extern u8 r8u_data_004a0750[];
extern u8 r8u_data_004a0778[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_004f2f24[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_00197cdc[];
extern u8 r8u_fnaddr_00197d6c[];
extern const GtPmf r8u_pmf_00488444;
extern const GtPmf r8u_pmf_0048844c;

u32 r8u_fn_001980c4(R8uV001980c4_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * tmp3 = 0;
    GtPmf ptr3;
    GtPmf ptr4;

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV001980c4_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a0750,ptr2);
    r8u_vcfn_001980c4_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_0016fb48();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_fnaddr_00197cdc);
    r8u_call_00386004(self,r8u_data_004f2f24,r8u_fnaddr_00197d6c);
    ptr4 = r8u_pmf_0048844c;
    ptr3 = r8u_pmf_00488444;
    return r8u_call_003effc4(self,r8u_data_004a0778,&ptr4,&ptr3);
}