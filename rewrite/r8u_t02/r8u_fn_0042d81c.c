/* GT PSP EBOOT 0x0042d81c - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern u64 r8u_call_0029e854(u32 p0);
extern u32 r8u_call_0042d7f4(void * p0, u64 value);

void *r8u_fn_0042d81c(u32 value, u32 value2, u32 value3)
{
    (void)value;

    u64 code = r8u_call_0029e854(value3);
    return gt_ptr_from_u32(r8u_call_0042d7f4(gt_ptr_from_u32(value2), code));
}