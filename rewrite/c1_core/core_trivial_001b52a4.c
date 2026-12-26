/* GT PSP EBOOT 0x001b52a4 - global getter at 0x004f0c7c */
#include "c1_core.h"

extern u32 g_004f0c7c;

u32 core_trivial_001b52a4(void)
{
    return g_004f0c7c;
}
