/* GT PSP EBOOT 0x001d0ca0 - global getter at 0x004f1170 */
#include "c1_core.h"

extern u32 g_004f1170;

u32 core_trivial_001d0ca0(void)
{
    return g_004f1170;
}
