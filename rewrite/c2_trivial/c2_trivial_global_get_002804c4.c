/* GT PSP EBOOT 0x002804c4 - read global word at 0x004fb4e4. */
#include "c2_trivial.h"

extern u32 c2_global_004fb4e4;

u32 c2_trivial_global_get_002804c4(void)
{
    return c2_global_004fb4e4;
}
