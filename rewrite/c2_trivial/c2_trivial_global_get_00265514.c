/* GT PSP EBOOT 0x00265514 - read global word at 0x004fb320. */
#include "c2_trivial.h"

extern u32 c2_global_004fb320;

u32 c2_trivial_global_get_00265514(void)
{
    return c2_global_004fb320;
}
