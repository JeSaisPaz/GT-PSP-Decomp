/* GT PSP EBOOT 0x002867f4 - read global word at 0x004fb5c8. */
#include "c2_trivial.h"

extern u32 c2_global_004fb5c8;

u32 c2_trivial_global_get_002867f4(void)
{
    return c2_global_004fb5c8;
}
