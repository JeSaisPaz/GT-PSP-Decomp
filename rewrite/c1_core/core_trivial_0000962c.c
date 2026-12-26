/* GT PSP EBOOT 0x0000962c - global getter at 0x004de9cc */
#include "c1_core.h"

extern u32 g_004de9cc;

u32 core_trivial_0000962c(void)
{
    return g_004de9cc;
}
