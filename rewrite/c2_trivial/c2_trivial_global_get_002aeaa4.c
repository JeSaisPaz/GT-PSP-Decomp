/* GT PSP EBOOT 0x002aeaa4 - read global word at 0x004fb8ec. */
#include "c2_trivial.h"

extern u32 c2_global_004fb8ec;

u32 c2_trivial_global_get_002aeaa4(void)
{
    return c2_global_004fb8ec;
}
