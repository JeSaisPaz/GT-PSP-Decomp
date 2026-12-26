/* GT PSP EBOOT 0x00332284 - read global word at 0x005654c8. */
#include "c2_trivial.h"

extern u32 c2_global_005654c8;

u32 c2_trivial_global_get_00332284(void)
{
    return c2_global_005654c8;
}
