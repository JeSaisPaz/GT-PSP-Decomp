/* GT PSP EBOOT 0x001bf5f0 - global getter at 0x004f0e40 */
#include "c1_core.h"

extern u32 g_004f0e40;

u32 core_trivial_001bf5f0(void)
{
    return g_004f0e40;
}
