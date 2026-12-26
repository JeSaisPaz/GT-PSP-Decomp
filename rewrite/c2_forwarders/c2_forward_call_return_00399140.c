/* GT PSP EBOOT 0x00399140 - call target 0x00399090 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00399140(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00399090();
    return res;
}
