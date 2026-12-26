/* GT PSP EBOOT 0x00266ca8 - read global word at 0x004fb33c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb33c;

u32 c2_trivial_global_get_00266ca8(void)
{
    return c2_global_004fb33c;
}
