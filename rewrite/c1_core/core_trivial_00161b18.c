/* GT PSP EBOOT 0x00161b18 - global getter at 0x004efa78 */
#include "c1_core.h"

extern u32 g_004efa78;

u32 core_trivial_00161b18(void)
{
    return g_004efa78;
}
