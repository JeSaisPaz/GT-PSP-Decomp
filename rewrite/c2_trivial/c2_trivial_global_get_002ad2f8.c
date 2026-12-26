/* GT PSP EBOOT 0x002ad2f8 - read global word at 0x004fb8d0. */
#include "c2_trivial.h"

extern u32 c2_global_004fb8d0;

u32 c2_trivial_global_get_002ad2f8(void)
{
    return c2_global_004fb8d0;
}
