/* GT PSP EBOOT 0x003c167c - call target 0x003c10ac and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c167c(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c10ac();
    return res;
}
