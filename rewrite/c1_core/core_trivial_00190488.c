/* GT PSP EBOOT 0x00190488 - global getter at 0x004f0468 */
#include "c1_core.h"

extern u32 g_004f0468;

u32 core_trivial_00190488(void)
{
    return g_004f0468;
}
