/* GT PSP EBOOT 0x004420a8 - call target 0x0044205c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_004420a8(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_0044205c(p0);
    return res;
}
