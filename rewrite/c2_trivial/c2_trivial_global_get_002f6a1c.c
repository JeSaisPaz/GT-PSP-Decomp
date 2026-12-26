/* GT PSP EBOOT 0x002f6a1c - read global word at 0x005432a0. */
#include "c2_trivial.h"

extern u32 c2_global_005432a0;

u32 c2_trivial_global_get_002f6a1c(void)
{
    return c2_global_005432a0;
}
