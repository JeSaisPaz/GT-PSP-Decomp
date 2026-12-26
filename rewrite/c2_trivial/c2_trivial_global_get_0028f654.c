/* GT PSP EBOOT 0x0028f654 - read global word at 0x004fb648. */
#include "c2_trivial.h"

extern u32 c2_global_004fb648;

u32 c2_trivial_global_get_0028f654(void)
{
    return c2_global_004fb648;
}
