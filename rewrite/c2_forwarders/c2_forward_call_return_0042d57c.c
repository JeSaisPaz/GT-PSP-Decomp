/* GT PSP EBOOT 0x0042d57c - call target 0x0029eab8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0042d57c(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0029eab8(p0);
    return res;
}
