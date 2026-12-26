/* GT PSP EBOOT 0x0019eb50 - global getter at 0x004f0860 */
#include "c1_core.h"

extern u32 g_004f0860;

u32 core_trivial_0019eb50(void)
{
    return g_004f0860;
}
