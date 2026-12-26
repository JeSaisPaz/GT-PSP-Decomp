/* GT PSP EBOOT 0x003b56fc - call target 0x003b564c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003b56fc(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003b564c();
    return res;
}
