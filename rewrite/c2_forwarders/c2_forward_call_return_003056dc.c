/* GT PSP EBOOT 0x003056dc - call target 0x003056bc and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_003056dc(void * p0, void * p1)
{
    volatile u32 res;
    res = c2_fwd_callee_003056bc(p0, p1);
    return res;
}
