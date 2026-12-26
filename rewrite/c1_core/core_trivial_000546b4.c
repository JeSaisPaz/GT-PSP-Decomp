/* GT PSP EBOOT 0x000546b4 - global getter at 0x004ded3c */
#include "c1_core.h"

extern u32 g_004ded3c;

u32 core_trivial_000546b4(void)
{
    return g_004ded3c;
}
