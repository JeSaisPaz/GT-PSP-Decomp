/* GT PSP EBOOT 0x002b1f80 - call target 0x00435d10 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_002b1f80(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_00435d10(p0);
    return res;
}
