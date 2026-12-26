/* GT PSP EBOOT 0x000075cc - global getter at 0x004de994 */
#include "c1_core.h"

extern u32 g_004de994;

u32 core_trivial_000075cc(void)
{
    return g_004de994;
}
