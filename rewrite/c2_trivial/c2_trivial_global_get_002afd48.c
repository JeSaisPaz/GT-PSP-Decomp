/* GT PSP EBOOT 0x002afd48 - read global word at 0x004fb90c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb90c;

u32 c2_trivial_global_get_002afd48(void)
{
    return c2_global_004fb90c;
}
