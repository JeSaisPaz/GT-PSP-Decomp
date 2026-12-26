/* GT PSP EBOOT 0x003c1e58 - call target 0x003c1da8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c1e58(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c1da8();
    return res;
}
