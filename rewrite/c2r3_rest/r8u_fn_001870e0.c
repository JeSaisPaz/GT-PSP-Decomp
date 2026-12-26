/* GT PSP EBOOT 0x001870e0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001856cc(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern void r8u_call_00294c1c(void * p0, u32 p1);
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];

void r8u_fn_001870e0(R8uV001870e0_1 * self, u8 * other)
{
    u8 * ptr = 0;
    R8uV001870e0_1 * ptr2 = 0;
    u32 tmp = 0;
    u32 tmp2 = 0;
    u8 ptr3[4];
    u8 ptr4[4];
    u32 tmp3 = 0;
    R8uV001870e0_0 * tmp4 = 0;

    r8u_call_001856cc(&tmp4, other);
    if (tmp4 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9f0);
    }
    tmp = tmp4->f_1f0;
    tmp2 = tmp4->f_1ec;
    r8u_call_00294c1c(&tmp3,2);
    if (self != (void *)&tmp3) {
        r8u_call_00257ad8(self,tmp3);
    }
    r8u_call_002579ec(&tmp3);
    ptr2 = (void *)GT_LOAD_P(R8uV001870e0_4, self->f_0);
    if (ptr2 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9e8);
    }
    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV001870e0_4, ptr2->f_0)->f_88);
    r8u_call_00283eec(ptr4, gt_fpu_from_bits(tmp2));
    r8u_vcfn_001870e0_1(ptr, ptr2, 0, ptr4);
    r8u_call_002579ec(ptr4);
    ptr2 = (void *)GT_LOAD_P(R8uV001870e0_4, self->f_0);
    if (ptr2 == 0) {
        r8u_call_00257b7c(r8u_data_0049f9e8);
    }
    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV001870e0_4, ptr2->f_0)->f_88);
    r8u_call_00283eec(ptr3, gt_fpu_from_bits(tmp));
    r8u_vcfn_001870e0_2(ptr, ptr2, 1, ptr3);
    r8u_call_002579ec(ptr3);
    r8u_call_002579ec(&tmp4);
    return;
}