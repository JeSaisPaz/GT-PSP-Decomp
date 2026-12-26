/* GT PSP EBOOT 0x003c20c8 - call target 0x003c2018 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c20c8(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c2018();
    return res;
}
