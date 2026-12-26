/* GT PSP EBOOT 0x00190f90 - global getter at 0x004f04bc */
#include "c1_core.h"

extern u32 g_004f04bc;

u32 core_trivial_00190f90(void)
{
    return g_004f04bc;
}
