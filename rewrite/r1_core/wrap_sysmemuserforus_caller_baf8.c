/* GT PSP EBOOT 0x0001baf8 - store the value globally and allocate value*16 bytes into the second global. */
#include "r1_core.h"

u32 wrap_sysmemuserforus_caller_baf8(u32 value)
{
    u32 result;

    core_global_004dead0 = value;
    result = core_alloc_0036061c(value << 4);
    core_global_004deacc = result;
    return result;
}
