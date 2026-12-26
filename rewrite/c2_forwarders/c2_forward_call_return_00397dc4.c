/* GT PSP EBOOT 0x00397dc4 - call target 0x00397cb8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00397dc4(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00397cb8();
    return res;
}
