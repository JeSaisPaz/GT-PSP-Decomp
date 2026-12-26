/* GT PSP EBOOT 0x003c1fdc - call target 0x003c1da8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c1fdc(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c1da8();
    return res;
}
