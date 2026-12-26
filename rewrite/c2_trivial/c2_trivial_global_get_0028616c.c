/* GT PSP EBOOT 0x0028616c - read global word at 0x004fb5ac. */
#include "c2_trivial.h"

extern u32 c2_global_004fb5ac;

u32 c2_trivial_global_get_0028616c(void)
{
    return c2_global_004fb5ac;
}
