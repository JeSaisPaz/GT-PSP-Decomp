/* GT PSP EBOOT 0x00399c34 - call target 0x00399b84 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00399c34(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00399b84();
    return res;
}
