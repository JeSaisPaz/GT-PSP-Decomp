/* GT PSP EBOOT 0x00280c8c - read global word at 0x004fb500. */
#include "c2_trivial.h"

extern u32 c2_global_004fb500;

u32 c2_trivial_global_get_00280c8c(void)
{
    return c2_global_004fb500;
}
