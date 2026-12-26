/* GT PSP EBOOT 0x001c8898 - global getter at 0x004f0f8c */
#include "c1_core.h"

extern u32 g_004f0f8c;

u32 core_trivial_001c8898(void)
{
    return g_004f0f8c;
}
