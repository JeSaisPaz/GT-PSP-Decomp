/* GT PSP EBOOT 0x00294330 - read global word at 0x004fb6c4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb6c4;

u32 c2_trivial_global_get_00294330(void)
{
    return c2_global_004fb6c4;
}
