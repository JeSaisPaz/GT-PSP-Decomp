/* GT PSP EBOOT 0x0027ea5c - read global word at 0x004fb4c8. */
#include "c2_trivial.h"

extern u32 c2_global_004fb4c8;

u32 c2_trivial_global_get_0027ea5c(void)
{
    return c2_global_004fb4c8;
}
