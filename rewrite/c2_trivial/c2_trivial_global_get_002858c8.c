/* GT PSP EBOOT 0x002858c8 - read global word at 0x004fb590. */
#include "c2_trivial.h"

extern u32 c2_global_004fb590;

u32 c2_trivial_global_get_002858c8(void)
{
    return c2_global_004fb590;
}
