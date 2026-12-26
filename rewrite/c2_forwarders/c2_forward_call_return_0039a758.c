/* GT PSP EBOOT 0x0039a758 - call target 0x0039a6a8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0039a758(void)
{
    volatile u32 res;
    res = c2_fwd_callee_0039a6a8();
    return res;
}
