/* GT PSP EBOOT 0x002b1fcc - call target 0x00435e0c and return its result. */
#include "c2_forwarders.h"

u32 c2_forward_call_return_002b1fcc(void * p0)
{
    volatile u32 res;
    res = (u32) c2_fwd_callee_00435e0c(p0);
    return res;
}
