/* GT PSP EBOOT 0x0031d3f8 - read global word at 0x00564b70. */
#include "c2_trivial.h"

extern u32 c2_global_00564b70;

u32 c2_trivial_global_get_0031d3f8(void)
{
    return c2_global_00564b70;
}
