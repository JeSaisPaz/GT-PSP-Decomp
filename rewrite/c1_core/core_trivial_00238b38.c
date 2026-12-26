/* GT PSP EBOOT 0x00238b38 - global getter at 0x004f27bc */
#include "c1_core.h"

extern u32 g_004f27bc;

u32 core_trivial_00238b38(void)
{
    return g_004f27bc;
}
