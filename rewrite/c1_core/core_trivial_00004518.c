/* GT PSP EBOOT 0x00004518 - global getter at 0x004de8fc */
#include "c1_core.h"

extern u32 g_004de8fc;

u32 core_trivial_00004518(void)
{
    return g_004de8fc;
}
