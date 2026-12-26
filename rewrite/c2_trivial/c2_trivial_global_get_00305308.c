/* GT PSP EBOOT 0x00305308 - read global word at 0x00543450. */
#include "c2_trivial.h"

extern u32 c2_global_00543450;

u32 c2_trivial_global_get_00305308(void)
{
    return c2_global_00543450;
}
