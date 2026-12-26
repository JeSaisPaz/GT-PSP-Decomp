/* GT PSP EBOOT 0x0028e19c - read global word at 0x004fb628. */
#include "c2_trivial.h"

extern u32 c2_global_004fb628;

u32 c2_trivial_global_get_0028e19c(void)
{
    return c2_global_004fb628;
}
