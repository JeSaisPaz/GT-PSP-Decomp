/* GT PSP EBOOT 0x00234a2c - global getter at 0x004f2768 */
#include "c1_core.h"

extern u32 g_004f2768;

u32 core_trivial_00234a2c(void)
{
    return g_004f2768;
}
