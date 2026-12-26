/* GT PSP EBOOT 0x00299890 - call target 0x002992d8 and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_00299890(void * p0, void * p1, void * p2)
{
    volatile u32 res;
    res = c2_fwd_callee_002992d8(p0, p1, p2);
    return res;
}
