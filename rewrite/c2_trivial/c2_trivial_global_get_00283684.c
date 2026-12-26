/* GT PSP EBOOT 0x00283684 - read global word at 0x004fb558. */
#include "c2_trivial.h"

extern u32 c2_global_004fb558;

u32 c2_trivial_global_get_00283684(void)
{
    return c2_global_004fb558;
}
