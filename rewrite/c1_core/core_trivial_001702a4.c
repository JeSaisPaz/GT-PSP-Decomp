/* GT PSP EBOOT 0x001702a4 - global getter at 0x004effb8 */
#include "c1_core.h"

extern u32 g_004effb8;

u32 core_trivial_001702a4(void)
{
    return g_004effb8;
}
