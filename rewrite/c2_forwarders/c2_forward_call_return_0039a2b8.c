/* GT PSP EBOOT 0x0039a2b8 - call target 0x0039a208 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0039a2b8(void)
{
    volatile u32 res;
    res = c2_fwd_callee_0039a208();
    return res;
}
