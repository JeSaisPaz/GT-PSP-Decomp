/* GT PSP EBOOT 0x002f6a04 - read global word at 0x005432a4. */
#include "c2_trivial.h"

extern u32 c2_global_005432a4;

u32 c2_trivial_global_get_002f6a04(void)
{
    return c2_global_005432a4;
}
