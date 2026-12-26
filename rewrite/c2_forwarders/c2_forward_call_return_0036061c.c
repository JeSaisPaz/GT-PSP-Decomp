/* GT PSP EBOOT 0x0036061c - call target 0x0035e344 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0036061c(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0035e344(p0);
    return res;
}
