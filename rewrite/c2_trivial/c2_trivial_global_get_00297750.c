/* GT PSP EBOOT 0x00297750 - read global word at 0x004fb6e0. */
#include "c2_trivial.h"

extern u32 c2_global_004fb6e0;

u32 c2_trivial_global_get_00297750(void)
{
    return c2_global_004fb6e0;
}
