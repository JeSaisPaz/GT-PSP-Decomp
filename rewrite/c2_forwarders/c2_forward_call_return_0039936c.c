/* GT PSP EBOOT 0x0039936c - call target 0x003992bc and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0039936c(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003992bc();
    return res;
}
