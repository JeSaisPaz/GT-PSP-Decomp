/* GT PSP EBOOT 0x00399f48 - call target 0x00399db0 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00399f48(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00399db0();
    return res;
}
