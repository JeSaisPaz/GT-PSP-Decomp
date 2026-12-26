/* GT PSP EBOOT 0x0026c1b8 - read global word at 0x004fb37c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb37c;

u32 c2_trivial_global_get_0026c1b8(void)
{
    return c2_global_004fb37c;
}
