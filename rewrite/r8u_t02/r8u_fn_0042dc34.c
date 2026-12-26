/* GT PSP EBOOT 0x0042dc34 - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern u32 r8u_call_0042d4bc(u32 p0);
extern u32 r8u_call_0042dc08(u32 p0, u32 p1);

void *r8u_fn_0042dc34(u32 value, u32 value2, u32 value3)
{
    u32 tmp;

    (void)value;

    tmp = r8u_call_0042d4bc(value3);
    return gt_ptr_from_u32(r8u_call_0042dc08(value2,tmp));
}