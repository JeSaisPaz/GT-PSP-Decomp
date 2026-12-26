/* GT PSP EBOOT 0x00009b48 - global getter at 0x004de9e8 */
#include "c1_core.h"

extern u32 g_004de9e8;

u32 core_trivial_00009b48(void)
{
    return g_004de9e8;
}
