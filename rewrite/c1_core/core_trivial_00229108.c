/* GT PSP EBOOT 0x00229108 - global getter at 0x004f2624 */
#include "c1_core.h"

extern u32 g_004f2624;

u32 core_trivial_00229108(void)
{
    return g_004f2624;
}
