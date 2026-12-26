/* GT PSP EBOOT 0x00284c04 - read global word at 0x004fb574. */
#include "c2_trivial.h"

extern u32 c2_global_004fb574;

u32 c2_trivial_global_get_00284c04(void)
{
    return c2_global_004fb574;
}
