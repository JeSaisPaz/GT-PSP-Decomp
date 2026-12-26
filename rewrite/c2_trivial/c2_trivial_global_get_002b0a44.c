/* GT PSP EBOOT 0x002b0a44 - read global word at 0x004fb928. */
#include "c2_trivial.h"

extern u32 c2_global_004fb928;

u32 c2_trivial_global_get_002b0a44(void)
{
    return c2_global_004fb928;
}
