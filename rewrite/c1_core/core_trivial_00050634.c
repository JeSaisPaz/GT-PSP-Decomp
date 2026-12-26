/* GT PSP EBOOT 0x00050634 - global getter at 0x004ded20 */
#include "c1_core.h"

extern u32 g_004ded20;

u32 core_trivial_00050634(void)
{
    return g_004ded20;
}
