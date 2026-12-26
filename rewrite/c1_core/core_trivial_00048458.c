/* GT PSP EBOOT 0x00048458 - global getter at 0x004decc4 */
#include "c1_core.h"

extern u32 g_004decc4;

u32 core_trivial_00048458(void)
{
    return g_004decc4;
}
