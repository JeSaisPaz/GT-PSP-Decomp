/* GT PSP EBOOT 0x002b1454 - read global word at 0x004fb948. */
#include "c2_trivial.h"

extern u32 c2_global_004fb948;

u32 c2_trivial_global_get_002b1454(void)
{
    return c2_global_004fb948;
}
