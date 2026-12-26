/* GT PSP EBOOT 0x00184ed8 - global getter at 0x004f02f4 */
#include "c1_core.h"

extern u32 g_004f02f4;

u32 core_trivial_00184ed8(void)
{
    return g_004f02f4;
}
