/* GT PSP EBOOT 0x00199000 - global getter at 0x004f070c */
#include "c1_core.h"

extern u32 g_004f070c;

u32 core_trivial_00199000(void)
{
    return g_004f070c;
}
