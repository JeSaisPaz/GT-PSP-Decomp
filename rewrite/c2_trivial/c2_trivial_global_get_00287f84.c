/* GT PSP EBOOT 0x00287f84 - read global word at 0x004fb5e4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb5e4;

u32 c2_trivial_global_get_00287f84(void)
{
    return c2_global_004fb5e4;
}
