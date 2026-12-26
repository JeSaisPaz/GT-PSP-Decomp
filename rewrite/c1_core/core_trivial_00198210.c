/* GT PSP EBOOT 0x00198210 - global getter at 0x004f06e0 */
#include "c1_core.h"

extern u32 g_004f06e0;

u32 core_trivial_00198210(void)
{
    return g_004f06e0;
}
