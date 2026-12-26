/* GT PSP EBOOT 0x003994ac - call target 0x003992bc and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003994ac(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003992bc();
    return res;
}
