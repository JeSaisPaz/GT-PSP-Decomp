/* GT PSP EBOOT 0x00148cb8 - global getter at 0x004eef08 */
#include "c1_core.h"

extern u32 g_004eef08;

u32 core_trivial_00148cb8(void)
{
    return g_004eef08;
}
