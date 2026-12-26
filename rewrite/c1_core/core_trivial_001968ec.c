/* GT PSP EBOOT 0x001968ec - global getter at 0x004f0648 */
#include "c1_core.h"

extern u32 g_004f0648;

u32 core_trivial_001968ec(void)
{
    return g_004f0648;
}
