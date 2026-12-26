/* GT PSP EBOOT 0x0026d9ac - read global word at 0x004fb3b4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb3b4;

u32 c2_trivial_global_get_0026d9ac(void)
{
    return c2_global_004fb3b4;
}
