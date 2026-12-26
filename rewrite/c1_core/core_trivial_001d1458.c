/* GT PSP EBOOT 0x001d1458 - global getter at 0x004f11a8 */
#include "c1_core.h"

extern u32 g_004f11a8;

u32 core_trivial_001d1458(void)
{
    return g_004f11a8;
}
