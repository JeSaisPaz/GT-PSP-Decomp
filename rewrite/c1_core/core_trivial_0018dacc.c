/* GT PSP EBOOT 0x0018dacc - global getter at 0x004f03ac */
#include "c1_core.h"

extern u32 g_004f03ac;

u32 core_trivial_0018dacc(void)
{
    return g_004f03ac;
}
