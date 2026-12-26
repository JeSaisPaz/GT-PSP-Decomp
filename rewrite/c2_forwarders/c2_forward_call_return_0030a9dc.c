/* GT PSP EBOOT 0x0030a9dc - call target 0x0030d3b4 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0030a9dc(void)
{
    volatile u32 res;
    res = c2_fwd_callee_0030d3b4();
    return res;
}
