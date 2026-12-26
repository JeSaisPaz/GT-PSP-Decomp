/* GT PSP EBOOT 0x0026cc44 - read global word at 0x004fb398. */
#include "c2_trivial.h"

extern u32 c2_global_004fb398;

u32 c2_trivial_global_get_0026cc44(void)
{
    return c2_global_004fb398;
}
