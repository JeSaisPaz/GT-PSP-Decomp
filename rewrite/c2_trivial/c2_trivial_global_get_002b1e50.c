/* GT PSP EBOOT 0x002b1e50 - read global word at 0x004fb964. */
#include "c2_trivial.h"

extern u32 c2_global_004fb964;

u32 c2_trivial_global_get_002b1e50(void)
{
    return c2_global_004fb964;
}
