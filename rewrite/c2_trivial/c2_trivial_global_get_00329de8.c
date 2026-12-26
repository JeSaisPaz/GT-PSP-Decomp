/* GT PSP EBOOT 0x00329de8 - read global word at 0x00564d60. */
#include "c2_trivial.h"

extern u32 c2_global_00564d60;

u32 c2_trivial_global_get_00329de8(void)
{
    return c2_global_00564d60;
}
