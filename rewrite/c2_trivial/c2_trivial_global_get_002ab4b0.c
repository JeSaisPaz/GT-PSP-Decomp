/* GT PSP EBOOT 0x002ab4b0 - read global word at 0x004fb898. */
#include "c2_trivial.h"

extern u32 c2_global_004fb898;

u32 c2_trivial_global_get_002ab4b0(void)
{
    return c2_global_004fb898;
}
