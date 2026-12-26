/* GT PSP EBOOT 0x001978ac - global getter at 0x004f06c4 */
#include "c1_core.h"

extern u32 g_004f06c4;

u32 core_trivial_001978ac(void)
{
    return g_004f06c4;
}
