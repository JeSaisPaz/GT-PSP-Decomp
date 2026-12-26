/* GT PSP EBOOT 0x00293338 - read global word at 0x004fb6a4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb6a4;

u32 c2_trivial_global_get_00293338(void)
{
    return c2_global_004fb6a4;
}
