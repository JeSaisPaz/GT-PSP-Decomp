/* GT PSP EBOOT 0x0042d8a0 - translated from EBOOT decompilation */
#include "r8u_t02.h"
#include "../include/gt_fpu.h"

extern float r8u_call_0029e898(u32 p0);
extern u32 r8u_call_0042d878(float p0, u32 p1);

void *r8u_fn_0042d8a0(u32 value, u32 value2, u32 value3)
{
    u32 tmp;

    (void)value;

    tmp = gt_fpu_bits(r8u_call_0029e898(value3));
    return gt_ptr_from_u32(r8u_call_0042d878(gt_fpu_from_bits(tmp),value2));
}