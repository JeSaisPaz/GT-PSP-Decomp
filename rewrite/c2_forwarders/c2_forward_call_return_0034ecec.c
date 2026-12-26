/* GT PSP EBOOT 0x0034ecec - call target 0x0034e9c8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_0034ecec(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0034e9c8(p0);
    return res;
}
