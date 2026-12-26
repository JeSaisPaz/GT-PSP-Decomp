/* GT PSP EBOOT 0x00272a94 - read global word at 0x004fb40c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb40c;

u32 c2_trivial_global_get_00272a94(void)
{
    return c2_global_004fb40c;
}
