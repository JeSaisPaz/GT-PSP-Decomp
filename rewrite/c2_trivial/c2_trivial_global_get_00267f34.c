/* GT PSP EBOOT 0x00267f34 - read global word at 0x004fb360. */
#include "c2_trivial.h"

extern u32 c2_global_004fb360;

u32 c2_trivial_global_get_00267f34(void)
{
    return c2_global_004fb360;
}
