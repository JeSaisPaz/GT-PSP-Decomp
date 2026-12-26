/* GT PSP EBOOT 0x0019e234 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern void r8u_call_0019cab4(float p0, u32 p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004c9990[];
extern u8 r8u_data_004c99f0[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_0019e234(u32 value, R8uV0019e234_x * other, float fvalue3)
{
  (void) fvalue3;
    s32 tmp = 0;
    u32 * ptr = 0;
    u8 ptr2[4];
    u32 tmp2 = 0;
    u8 * ptr3 = 0;
    void * ptr4 = 0;
    u32 tmp3 = 0;
    u32 * ptr5 = 0;

    (void)tmp3;
    (void)ptr5;

    ptr5 = &tmp2;
    ptr4 = r8u_data_00570fdc;
    tmp3 = 0xffffffff;
    ptr3 = r8u_data_004c99f0;
    r8u_vcfn_0019e234_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019e234_1, other->f_0)->f_8), other, &ptr3);
    ptr = (void *)((void *)(r8u_off((void *)(ptr4), -12)));
    ptr3 = r8u_data_004c9990;
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(ptr4), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c(ptr,ptr2);
    }
    r8u_call_0019cab4(gt_fpu_from_bits(tmp2),value);
    return;
}