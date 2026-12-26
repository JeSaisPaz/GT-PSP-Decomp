/* GT PSP EBOOT 0x001d0ff8 - global getter at 0x004f118c */
#include "c1_core.h"

extern u32 g_004f118c;

u32 core_trivial_001d0ff8(void)
{
    return g_004f118c;
}
