/* GT PSP EBOOT 0x001c00f4 - global getter at 0x004f0e60 */
#include "c1_core.h"

extern u32 g_004f0e60;

u32 core_trivial_001c00f4(void)
{
    return g_004f0e60;
}
