/* GT PSP EBOOT 0x001ba7f0 - global getter at 0x004f0d74 */
#include "c1_core.h"

extern u32 g_004f0d74;

u32 core_trivial_001ba7f0(void)
{
    return g_004f0d74;
}
