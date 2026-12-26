/* GT PSP EBOOT 0x003c19ec - call target 0x003c193c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003c19ec(void)
{
    volatile u32 res;
    res = c2_fwd_callee_003c193c();
    return res;
}
