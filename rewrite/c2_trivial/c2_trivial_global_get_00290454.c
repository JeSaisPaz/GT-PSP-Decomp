/* GT PSP EBOOT 0x00290454 - read global word at 0x004fb664. */
#include "c2_trivial.h"

extern u32 c2_global_004fb664;

u32 c2_trivial_global_get_00290454(void)
{
    return c2_global_004fb664;
}
