/* GT PSP EBOOT 0x0003f3c0 - global getter at 0x004dec54 */
#include "c1_core.h"

extern u32 g_004dec54;

u32 core_trivial_0003f3c0(void)
{
    return g_004dec54;
}
