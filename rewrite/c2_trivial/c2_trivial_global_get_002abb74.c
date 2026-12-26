/* GT PSP EBOOT 0x002abb74 - read global word at 0x004fb8b4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb8b4;

u32 c2_trivial_global_get_002abb74(void)
{
    return c2_global_004fb8b4;
}
