/* GT PSP EBOOT 0x001b63dc - global getter at 0x004f0ce4 */
#include "c1_core.h"

extern u32 g_004f0ce4;

u32 core_trivial_001b63dc(void)
{
    return g_004f0ce4;
}
