/* GT PSP EBOOT 0x001b0fc4 - global getter at 0x004f0bd4 */
#include "c1_core.h"

extern u32 g_004f0bd4;

u32 core_trivial_001b0fc4(void)
{
    return g_004f0bd4;
}
