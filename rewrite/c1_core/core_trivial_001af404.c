/* GT PSP EBOOT 0x001af404 - global getter at 0x004f0b8c */
#include "c1_core.h"

extern u32 g_004f0b8c;

u32 core_trivial_001af404(void)
{
    return g_004f0b8c;
}
