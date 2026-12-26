/* GT PSP EBOOT 0x001954e0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001922b8(u32 p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004c9990[];
extern u8 r8u_data_004c99d8[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_001954e0(u32 value, R8uV001954e0_x * other, float fvalue3)
{
  (void) fvalue3;
    s32 tmp = 0;
    u32 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * ptr3 = 0;
    u8 * ptr4 = 0;
    void * ptr5 = 0;
    u32 tmp3 = 0;
    u8 * ptr6 = 0;

    (void)tmp3;
    (void)ptr6;

    tmp3 = 0xffffffff;
    ptr5 = r8u_data_00570fdc;
    ptr3 = r8u_data_00570fdc;
    ptr4 = r8u_data_004c99d8;
    ptr6 = (u8 *)&ptr3;
    r8u_vcfn_001954e0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001954e0_1, other->f_0)->f_8), other, &ptr4);
    ptr = (void *)((void *)(r8u_off((void *)(ptr5), -12)));
    ptr4 = r8u_data_004c9990;
    if (ptr != (void *)r8u_data_00570fd0) {
        tmp = r8u_call_0035c804((void *)(r8u_off((void *)(ptr5), -4)),0xffffffff);
        if (tmp < 1) {
            r8u_call_0038142c(ptr,ptr2);
        }
    }
    r8u_call_001922b8(value,&ptr3);
    ptr = (void *)((void *)(r8u_off((void *)(ptr3), -12)));
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(ptr3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c(ptr,&tmp2);
    }
    return;
}