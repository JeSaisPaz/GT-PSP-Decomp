/* GT PSP EBOOT 0x003b9138 - call target 0x003b9034 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003b9138(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003b9034();
    return res;
}
