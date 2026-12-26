/* GT PSP EBOOT 0x00233d0c - global getter at 0x004f2748 */
#include "c1_core.h"

extern u32 g_004f2748;

u32 core_trivial_00233d0c(void)
{
    return g_004f2748;
}
