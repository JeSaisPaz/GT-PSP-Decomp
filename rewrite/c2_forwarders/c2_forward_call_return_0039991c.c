/* GT PSP EBOOT 0x0039991c - call target 0x00399714 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0039991c(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00399714();
    return res;
}
