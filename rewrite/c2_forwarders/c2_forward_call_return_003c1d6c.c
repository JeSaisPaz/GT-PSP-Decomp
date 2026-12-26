/* GT PSP EBOOT 0x003c1d6c - call target 0x003c193c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c1d6c(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c193c();
    return res;
}
