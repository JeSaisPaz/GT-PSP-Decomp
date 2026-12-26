/* GT PSP EBOOT 0x00282d80 - read global word at 0x004fb53c. */
#include "c2_trivial.h"

extern u32 c2_global_004fb53c;

u32 c2_trivial_global_get_00282d80(void)
{
    return c2_global_004fb53c;
}
