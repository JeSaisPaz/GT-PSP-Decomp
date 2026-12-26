/* GT PSP EBOOT 0x0026ecb4 - read global word at 0x004fb3d8. */
#include "c2_trivial.h"

extern u32 c2_global_004fb3d8;

u32 c2_trivial_global_get_0026ecb4(void)
{
    return c2_global_004fb3d8;
}
