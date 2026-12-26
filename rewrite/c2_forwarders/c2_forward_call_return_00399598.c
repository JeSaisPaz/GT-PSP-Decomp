/* GT PSP EBOOT 0x00399598 - call target 0x003994e8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00399598(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003994e8();
    return res;
}
