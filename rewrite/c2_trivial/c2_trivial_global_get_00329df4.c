/* GT PSP EBOOT 0x00329df4 - read global word at 0x00564d5c. */
#include "c2_trivial.h"

extern u32 c2_global_00564d5c;

u32 c2_trivial_global_get_00329df4(void)
{
    return c2_global_00564d5c;
}
