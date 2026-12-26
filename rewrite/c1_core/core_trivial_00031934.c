/* GT PSP EBOOT 0x00031934 - global getter at 0x004debc4 */
#include "c1_core.h"

extern u32 g_004debc4;

u32 core_trivial_00031934(void)
{
    return g_004debc4;
}
