/* GT PSP EBOOT 0x00188538 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_00188538(u32 * self, u32 value2, s32 value3, R8uV00188538_3 * fourth)
{
    R8uV00188538_0 * tmp = 0;
    R8uV00188538_3 * ptr = 0;
    u32 tmp2 = 0;
    R8uV00188538_2 * tmp3 = 0;
    R8uV00188538_1 * tmp4 = 0;
    u32 ptr2[2];

    if (value3 < 1) {
        r8u_call_001856cc(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            tmp2 = 0x8c6d8598;
        }  else {
            tmp2 = tmp4->f_1b0;
        }
        r8u_call_00283eec(ptr2, gt_fpu_from_bits(tmp2));
        if (self != (void *)ptr2) {
            r8u_call_00257ad8(self,ptr2[0]);
        }
        r8u_call_002579ec(ptr2);
        r8u_call_002579ec(&tmp4);
    }  else {
        r8u_call_001856cc(&tmp3, value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9e8);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        tmp2 = gt_fpu_bits(r8u_vcfn_00188538_1(GT_LOAD_P(void, tmp->f_54), ptr));
        tmp3->f_1b4 = 1;
        tmp3->f_1b0 = tmp2;
        tmp3->f_134 = tmp2;
        r8u_call_002579ec(&tmp3);
    }
    return;
}