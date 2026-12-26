/* GT PSP EBOOT 0x00315e84 - call target 0x00449a5c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00315e84(void * p0, void * p1)
{
    volatile u32 res;
    res = c2_fwd_callee_00449a5c(p0, p1);
    return res;
}
