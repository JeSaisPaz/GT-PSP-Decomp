/* GT PSP EBOOT 0x002358b0 - global getter at 0x004f2784 */
#include "c1_core.h"

extern u32 g_004f2784;

u32 core_trivial_002358b0(void)
{
    return g_004f2784;
}
