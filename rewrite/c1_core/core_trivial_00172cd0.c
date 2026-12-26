/* GT PSP EBOOT 0x00172cd0 - global getter at 0x004f0044 */
#include "c1_core.h"

extern u32 g_004f0044;

u32 core_trivial_00172cd0(void)
{
    return g_004f0044;
}
