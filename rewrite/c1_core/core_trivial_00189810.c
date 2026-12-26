/* GT PSP EBOOT 0x00189810 - global getter at 0x004f0370 */
#include "c1_core.h"

extern u32 g_004f0370;

u32 core_trivial_00189810(void)
{
    return g_004f0370;
}
