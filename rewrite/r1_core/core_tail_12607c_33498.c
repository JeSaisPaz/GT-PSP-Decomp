/* GT PSP EBOOT 0x00033498 - tail-call 0x0012607c with a0 = a1. */
#include "r1_core.h"

u32 core_tail_12607c_33498(u32 a0, u32 a1)
{
    (void)a0;
    return fn_0012607c(a1);
}
