/* GT PSP EBOOT 0x002a8464 - read global word at 0x004fb86c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb86c;

u32 c2_trivial_global_get_002a8464(void)
{
    return c2_global_004fb86c;
}
