/* GT PSP EBOOT 0x0039a66c - call target 0x0039a47c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0039a66c(void)
{
    volatile u32 res;
    res = c2_fwd_callee_0039a47c();
    return res;
}
