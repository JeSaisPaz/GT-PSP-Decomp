/* GT PSP EBOOT 0x0034ed08 - call target 0x0034ea08 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0034ed08(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0034ea08(p0);
    return res;
}
