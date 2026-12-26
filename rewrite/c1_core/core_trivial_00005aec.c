/* GT PSP EBOOT 0x00005aec - global getter at 0x004de940 */
#include "c1_core.h"

extern u32 g_004de940;

u32 core_trivial_00005aec(void)
{
    return g_004de940;
}
