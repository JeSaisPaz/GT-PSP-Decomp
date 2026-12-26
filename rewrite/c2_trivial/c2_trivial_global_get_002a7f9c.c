/* GT PSP EBOOT 0x002a7f9c - read global word at 0x004fb850. */
#include "c2_trivial.h"

extern u32 c2_global_004fb850;

u32 c2_trivial_global_get_002a7f9c(void)
{
    return c2_global_004fb850;
}
