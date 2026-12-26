/* GT PSP EBOOT 0x003292c0 - read global word at 0x00564cf8. */
#include "c2_trivial.h"

extern u32 c2_global_00564cf8;

u32 c2_trivial_global_get_003292c0(void)
{
    return c2_global_00564cf8;
}
