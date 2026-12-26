/* GT PSP EBOOT 0x003b5910 - call target 0x003b5860 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003b5910(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003b5860();
    return res;
}
