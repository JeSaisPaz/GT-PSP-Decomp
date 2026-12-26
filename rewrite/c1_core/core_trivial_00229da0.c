/* GT PSP EBOOT 0x00229da0 - global getter at 0x004f2640 */
#include "c1_core.h"

extern u32 g_004f2640;

u32 core_trivial_00229da0(void)
{
    return g_004f2640;
}
