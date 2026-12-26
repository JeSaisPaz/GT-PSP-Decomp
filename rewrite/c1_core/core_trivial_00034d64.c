/* GT PSP EBOOT 0x00034d64 - global getter at 0x004dec14 */
#include "c1_core.h"

extern u32 g_004dec14;

u32 core_trivial_00034d64(void)
{
    return g_004dec14;
}
