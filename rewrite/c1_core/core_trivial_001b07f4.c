/* GT PSP EBOOT 0x001b07f4 - global getter at 0x004f0bb8 */
#include "c1_core.h"

extern u32 g_004f0bb8;

u32 core_trivial_001b07f4(void)
{
    return g_004f0bb8;
}
