/* GT PSP EBOOT 0x0003d738 - global getter at 0x004dec38 */
#include "c1_core.h"

extern u32 g_004dec38;

u32 core_trivial_0003d738(void)
{
    return g_004dec38;
}
