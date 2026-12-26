/* GT PSP EBOOT 0x001b5e60 - global getter at 0x004f0cb8 */
#include "c1_core.h"

extern u32 g_004f0cb8;

u32 core_trivial_001b5e60(void)
{
    return g_004f0cb8;
}
