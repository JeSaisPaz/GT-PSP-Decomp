/* GT PSP EBOOT 0x00232d2c - global getter at 0x004f2710 */
#include "c1_core.h"

extern u32 g_004f2710;

u32 core_trivial_00232d2c(void)
{
    return g_004f2710;
}
