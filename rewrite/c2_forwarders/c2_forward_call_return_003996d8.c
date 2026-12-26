/* GT PSP EBOOT 0x003996d8 - call target 0x003994e8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003996d8(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003994e8();
    return res;
}
