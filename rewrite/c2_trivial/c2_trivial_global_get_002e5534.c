/* GT PSP EBOOT 0x002e5534 - read global word at 0x0053ca40. */
#include "c2_trivial.h"

extern u32 c2_global_0053ca40;

u32 c2_trivial_global_get_002e5534(void)
{
    return c2_global_0053ca40;
}
