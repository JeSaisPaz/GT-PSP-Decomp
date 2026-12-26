/* GT PSP EBOOT 0x00332278 - read global word at 0x005654cc. */
#include "c2_trivial.h"

extern u32 c2_global_005654cc;

u32 c2_trivial_global_get_00332278(void)
{
    return c2_global_005654cc;
}
