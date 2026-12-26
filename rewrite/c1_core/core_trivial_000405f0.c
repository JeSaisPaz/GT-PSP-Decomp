/* GT PSP EBOOT 0x000405f0 - global getter at 0x004dec70 */
#include "c1_core.h"

extern u32 g_004dec70;

u32 core_trivial_000405f0(void)
{
    return g_004dec70;
}
