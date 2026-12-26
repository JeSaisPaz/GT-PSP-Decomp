/* GT PSP EBOOT 0x0021de28 - global getter at 0x004f24bc */
#include "c1_core.h"

extern u32 g_004f24bc;

u32 core_trivial_0021de28(void)
{
    return g_004f24bc;
}
