/* GT PSP EBOOT 0x002a7ad4 - read global word at 0x004fb834. */
#include "c2_trivial.h"

extern u32 c2_global_004fb834;

u32 c2_trivial_global_get_002a7ad4(void)
{
    return c2_global_004fb834;
}
