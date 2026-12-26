/* GT PSP EBOOT 0x001796c0 - global getter at 0x004f00bc */
#include "c1_core.h"

extern u32 g_004f00bc;

u32 core_trivial_001796c0(void)
{
    return g_004f00bc;
}
