/* GT PSP EBOOT 0x00281448 - read global word at 0x004fb51c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb51c;

u32 c2_trivial_global_get_00281448(void)
{
    return c2_global_004fb51c;
}
