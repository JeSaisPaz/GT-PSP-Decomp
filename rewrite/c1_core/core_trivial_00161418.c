/* GT PSP EBOOT 0x00161418 - global getter at 0x004efa4c */
#include "c1_core.h"

extern u32 g_004efa4c;

u32 core_trivial_00161418(void)
{
    return g_004efa4c;
}
