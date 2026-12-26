/* GT PSP EBOOT 0x00264cd4 - read global word at 0x004fb304. */
#include "c2_trivial.h"

extern u32 c2_global_004fb304;

u32 c2_trivial_global_get_00264cd4(void)
{
    return c2_global_004fb304;
}
