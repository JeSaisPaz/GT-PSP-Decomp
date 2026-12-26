/* GT PSP EBOOT 0x000064f4 - global getter at 0x004de95c */
#include "c1_core.h"

extern u32 g_004de95c;

u32 core_trivial_000064f4(void)
{
    return g_004de95c;
}
