/* GT PSP EBOOT 0x00006a10 - global getter at 0x004de978 */
#include "c1_core.h"

extern u32 g_004de978;

u32 core_trivial_00006a10(void)
{
    return g_004de978;
}
