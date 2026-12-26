/* GT PSP EBOOT 0x0017321c - global getter at 0x004f0060 */
#include "c1_core.h"

extern u32 g_004f0060;

u32 core_trivial_0017321c(void)
{
    return g_004f0060;
}
