/* GT PSP EBOOT 0x0023a980 - global getter at 0x004f2840 */
#include "c1_core.h"

extern u32 g_004f2840;

u32 core_trivial_0023a980(void)
{
    return g_004f2840;
}
