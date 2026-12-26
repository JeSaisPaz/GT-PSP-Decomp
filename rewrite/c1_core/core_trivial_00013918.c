/* GT PSP EBOOT 0x00013918 - global getter at 0x004dea94 */
#include "c1_core.h"

extern u32 g_004dea94;

u32 core_trivial_00013918(void)
{
    return g_004dea94;
}
