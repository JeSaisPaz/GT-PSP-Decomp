/* GT PSP EBOOT 0x003292b4 - read global word at 0x00564d40. */
#include "c2_trivial.h"

extern u32 c2_global_00564d40;

u32 c2_trivial_global_get_003292b4(void)
{
    return c2_global_00564d40;
}
