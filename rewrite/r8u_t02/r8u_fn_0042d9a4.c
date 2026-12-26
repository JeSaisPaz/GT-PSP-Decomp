/* GT PSP EBOOT 0x0042d9a4 - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern u64 r8u_call_0029e9ec(u32 p0);
extern u32 r8u_call_0042d97c(void * p0, u64 value);

void *r8u_fn_0042d9a4(u32 value, u32 value2, u32 value3)
{
    (void)value;

    u64 code = r8u_call_0029e9ec(value3);
    return gt_ptr_from_u32(r8u_call_0042d97c(gt_ptr_from_u32(value2), code));
}