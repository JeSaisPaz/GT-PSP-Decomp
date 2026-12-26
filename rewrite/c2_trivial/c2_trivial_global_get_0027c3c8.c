/* GT PSP EBOOT 0x0027c3c8 - read global word at 0x004fb490. */
#include "c2_trivial.h"

extern u32 c2_global_004fb490;

u32 c2_trivial_global_get_0027c3c8(void)
{
    return c2_global_004fb490;
}
