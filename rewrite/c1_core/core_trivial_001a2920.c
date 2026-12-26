/* GT PSP EBOOT 0x001a2920 - global getter at 0x004f098c */
#include "c1_core.h"

extern u32 g_004f098c;

u32 core_trivial_001a2920(void)
{
    return g_004f098c;
}
