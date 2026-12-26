/* GT PSP EBOOT 0x0027ced0 - read global word at 0x004fb4ac. */
#include "c2_trivial.h"

extern u32 c2_global_004fb4ac;

u32 c2_trivial_global_get_0027ced0(void)
{
    return c2_global_004fb4ac;
}
