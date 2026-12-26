/* GT PSP EBOOT 0x00305314 - read global word at 0x005433bc. */
#include "c2_trivial.h"

extern u32 c2_global_005433bc;

u32 c2_trivial_global_get_00305314(void)
{
    return c2_global_005433bc;
}
