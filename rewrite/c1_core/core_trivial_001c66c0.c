/* GT PSP EBOOT 0x001c66c0 - global getter at 0x004f0ee4 */
#include "c1_core.h"

extern u32 g_004f0ee4;

u32 core_trivial_001c66c0(void)
{
    return g_004f0ee4;
}
