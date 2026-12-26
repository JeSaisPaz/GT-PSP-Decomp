/* GT PSP EBOOT 0x0019f61c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_0019f54c(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0bf4[];
extern u8 r8u_data_004a0d28[];

void r8u_fn_0019f61c(u32 value, u32 value2, s32 value3, R8uV0019f61c_0 * fourth)
{
    R8uV0019f61c_x * ptr = 0;
    u32 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 ptr2[4];

    (void)value;

    if (1 < value3) {
        r8u_call_0019f54c(&tmp2, value2);
        if (tmp2 == 0) {
            r8u_call_00257b7c(r8u_data_004a0d28);
        }
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0bf4);
        }
        tmp = gt_fpu_bits(r8u_vcfn_0019f61c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019f61c_1, ptr->f_0)->f_54), ptr));
        ptr = (void *)GT_LOAD_P(void, fourth->f_4);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0bf4);
        }
        tmp3 = gt_fpu_bits(r8u_vcfn_0019f61c_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0019f61c_1, ptr->f_0)->f_54), ptr));
        ptr2[0] = 0;
        tmp5 = 0;
        tmp4 = tmp;
        r8u_call_001669c4(tmp2,ptr2,&tmp5,&tmp4,&tmp3);
        r8u_call_002579ec(&tmp2);
    }
    return;
}