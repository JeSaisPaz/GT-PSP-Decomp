/* GT PSP EBOOT 0x00291a28 - read global word at 0x004fb680. */
#include "c2_trivial.h"

extern u32 c2_global_004fb680;

u32 c2_trivial_global_get_00291a28(void)
{
    return c2_global_004fb680;
}
