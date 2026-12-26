/* GT PSP EBOOT 0x001c0100 - global getter at 0x004f0e78 */
#include "c1_core.h"

extern u32 g_004f0e78;

u32 core_trivial_001c0100(void)
{
    return g_004f0e78;
}
