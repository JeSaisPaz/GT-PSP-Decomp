/* GT PSP EBOOT 0x001727ac - global getter at 0x004f0028 */
#include "c1_core.h"

extern u32 g_004f0028;

u32 core_trivial_001727ac(void)
{
    return g_004f0028;
}
