/* GT PSP EBOOT 0x000310a0 - global getter at 0x004deba8 */
#include "c1_core.h"

extern u32 g_004deba8;

u32 core_trivial_000310a0(void)
{
    return g_004deba8;
}
