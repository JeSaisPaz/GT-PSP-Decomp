/* GT PSP EBOOT 0x00399a08 - call target 0x00399958 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00399a08(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00399958();
    return res;
}
