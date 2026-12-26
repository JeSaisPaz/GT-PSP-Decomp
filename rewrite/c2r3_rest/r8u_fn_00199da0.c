/* GT PSP EBOOT 0x00199da0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_00199164(u32 p0);
extern u32 r8u_call_00199214(float p0, u32 p1);
extern void r8u_call_00199d60(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a085c[];
extern u8 r8u_data_004a096c[];

void r8u_fn_00199da0(u32 value, u32 value2, s32 value3, R8uV00199da0_0 * fourth)
{
    s32 tmp = 0;
    R8uV00199da0_0 * ptr = 0;
    float tmp2 = 0.0f;
    s32 ptr2[4];

    (void)value;

    r8u_call_00199d60(ptr2, value2);
    tmp = ptr2[0];
    if (ptr2[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a096c);
    }
    tmp2 = gt_fpu_bits(r8u_call_00199164(tmp));
    if (0 < value3) {
        ptr = (void *)GT_LOAD_P(R8uV00199da0_1, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a085c);
        }
        tmp2 = r8u_vcfn_00199da0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00199da0_1, ptr->f_0)->f_54), ptr);
    }
    if (ptr2[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a096c);
    }
    r8u_call_00199214(tmp2,ptr2[0]);
    r8u_call_002579ec(ptr2);
    return;
}