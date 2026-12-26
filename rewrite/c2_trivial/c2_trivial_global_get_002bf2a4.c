/* GT PSP EBOOT 0x002bf2a4 - read global word at 0x004fbcb0. */
#include "c2_trivial.h"

extern u32 c2_global_004fbcb0;

u32 c2_trivial_global_get_002bf2a4(void)
{
    return c2_global_004fbcb0;
}
