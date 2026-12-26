/* GT PSP EBOOT 0x0023a998 - global getter at 0x004f2810 */
#include "c1_core.h"

extern u32 g_004f2810;

u32 core_trivial_0023a998(void)
{
    return g_004f2810;
}
