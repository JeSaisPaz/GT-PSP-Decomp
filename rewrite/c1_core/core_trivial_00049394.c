/* GT PSP EBOOT 0x00049394 - global getter at 0x004dece0 */
#include "c1_core.h"

extern u32 g_004dece0;

u32 core_trivial_00049394(void)
{
    return g_004dece0;
}
