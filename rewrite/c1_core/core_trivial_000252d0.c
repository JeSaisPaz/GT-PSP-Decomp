/* GT PSP EBOOT 0x000252d0 - global getter at 0x004deb54 */
#include "c1_core.h"

extern u32 g_004deb54;

u32 core_trivial_000252d0(void)
{
    return g_004deb54;
}
