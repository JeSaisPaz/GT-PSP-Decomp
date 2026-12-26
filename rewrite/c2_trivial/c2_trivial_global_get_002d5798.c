/* GT PSP EBOOT 0x002d5798 - read global word at 0x0053c5d8. */
#include "c2_trivial.h"

extern u32 c2_global_0053c5d8;

u32 c2_trivial_global_get_002d5798(void)
{
    return c2_global_0053c5d8;
}
