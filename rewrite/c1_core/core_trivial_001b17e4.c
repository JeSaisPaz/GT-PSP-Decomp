/* GT PSP EBOOT 0x001b17e4 - global getter at 0x004f0c00 */
#include "c1_core.h"

extern u32 g_004f0c00;

u32 core_trivial_001b17e4(void)
{
    return g_004f0c00;
}
