/* GT PSP EBOOT 0x001a48b8 - global getter at 0x004f09d4 */
#include "c1_core.h"

extern u32 g_004f09d4;

u32 core_trivial_001a48b8(void)
{
    return g_004f09d4;
}
