/* GT PSP EBOOT 0x00354e1c - read global word at 0x00568e9c. */
#include "c2_trivial.h"

extern u32 c2_global_00568e9c;

u32 c2_trivial_global_get_00354e1c(void)
{
    return c2_global_00568e9c;
}
