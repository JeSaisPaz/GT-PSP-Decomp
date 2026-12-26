/* GT PSP EBOOT 0x0022f09c - global getter at 0x004f26bc */
#include "c1_core.h"

extern u32 g_004f26bc;

u32 core_trivial_0022f09c(void)
{
    return g_004f26bc;
}
