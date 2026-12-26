/* GT PSP EBOOT 0x0042d920 - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern u64 r8u_call_0042d444(u32 p0);
extern u32 r8u_call_0042d8f8(u32 p0, u64 p1);

void *r8u_fn_0042d920(u32 value, u32 value2, u32 value3)
{
    (void)value;

    return gt_ptr_from_u32(r8u_call_0042d8f8(value2, r8u_call_0042d444(value3)));
}