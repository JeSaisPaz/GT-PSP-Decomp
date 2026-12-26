/* GT PSP EBOOT 0x00388590 - call target 0x0029eafc and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00388590(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0029eafc(p0);
    return res;
}
