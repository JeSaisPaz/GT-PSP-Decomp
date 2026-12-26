/* GT PSP EBOOT 0x003c1070 - call target 0x00398ebc and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c1070(void)
{
    volatile u32 res;
    res = c2_fwd_callee_00398ebc();
    return res;
}
