/* GT PSP EBOOT 0x00230d34 - global getter at 0x004f26f4 */
#include "c1_core.h"

extern u32 g_004f26f4;

u32 core_trivial_00230d34(void)
{
    return g_004f26f4;
}
