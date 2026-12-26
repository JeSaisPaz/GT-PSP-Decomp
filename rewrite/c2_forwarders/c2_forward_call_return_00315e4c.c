/* GT PSP EBOOT 0x00315e4c - call target 0x004494ec and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00315e4c(float p0, void * p1)
{
    volatile u32 res;
    res = c2_fwd_callee_004494ec(p0, p1);
    return res;
}
