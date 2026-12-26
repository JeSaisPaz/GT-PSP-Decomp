/* GT PSP EBOOT 0x00041754 - global getter at 0x004dec8c */
#include "c1_core.h"

extern u32 g_004dec8c;

u32 core_trivial_00041754(void)
{
    return g_004dec8c;
}
