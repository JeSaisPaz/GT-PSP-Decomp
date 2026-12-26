/* GT PSP EBOOT 0x002e4044 - call target 0x002e34f4 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_002e4044(void * p0)
{
    volatile u32 res;
    res = c2_fwd_callee_002e34f4(p0);
    return res;
}
