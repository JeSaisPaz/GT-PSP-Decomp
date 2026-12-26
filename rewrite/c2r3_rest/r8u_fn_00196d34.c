/* GT PSP EBOOT 0x00196d34 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001969e4(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern void r8u_call_00196c9c(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4);
extern void r8u_call_001fc4f8(float, float, void *);

void r8u_fn_00196d34(float value, float value2, u32 value3, u8 * fourth, u8 * arg_ptr_4)
{
  (void) arg_ptr_4;
  (void) fourth;
  (void) arg_ptr_4;
  (void) fourth;
    s32 tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;

    r8u_call_001fc4f8(value, value2, gt_ptr_from_u32(value3));
    r8u_call_001969e4(value3,&tmp,&tmp2,&tmp3,&tmp4);
    tmp = (s32)(value * (float)tmp + 0.5f);
    tmp2 = (s32)(value * (float)tmp2 + 0.5f);
    tmp3 = (s32)(value2 * (float)tmp3 + 0.5f);
    tmp4 = (s32)(value2 * (float)tmp4 + 0.5f);
    r8u_call_00196c9c(value3,tmp,tmp2,tmp3,tmp4);
    return;
}