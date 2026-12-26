/* GT PSP EBOOT 0x002e5528 - read global word at 0x0053ca3c. */
#include "c2_trivial.h"

extern u32 c2_global_0053ca3c;

u32 c2_trivial_global_get_002e5528(void)
{
    return c2_global_0053ca3c;
}
