/* GT PSP EBOOT 0x000333f4 - global getter at 0x004debf8 */
#include "c1_core.h"

extern u32 g_004debf8;

u32 core_trivial_000333f4(void)
{
    return g_004debf8;
}
