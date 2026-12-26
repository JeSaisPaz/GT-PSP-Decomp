/* GT PSP EBOOT 0x002396cc - global getter at 0x004f27dc */
#include "c1_core.h"

extern u32 g_004f27dc;

u32 core_trivial_002396cc(void)
{
    return g_004f27dc;
}
