/* GT PSP EBOOT 0x002d5860 - read global word at 0x0053c5e4. */
#include "c2_trivial.h"

extern u32 c2_global_0053c5e4;

u32 c2_trivial_global_get_002d5860(void)
{
    return c2_global_0053c5e4;
}
