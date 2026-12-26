/* GT PSP EBOOT 0x00373d40 - call target 0x003756c4 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00373d40(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003756c4();
    return res;
}
