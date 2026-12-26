/* GT PSP EBOOT 0x001c00a0 - global getter at 0x004f0e90 */
#include "c1_core.h"

extern u32 g_004f0e90;

u32 core_trivial_001c00a0(void)
{
    return g_004f0e90;
}
