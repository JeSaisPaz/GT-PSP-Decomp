/* GT PSP EBOOT 0x0042d474 - call target 0x0029e964 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0042d474(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0029e964(p0);
    return res;
}
