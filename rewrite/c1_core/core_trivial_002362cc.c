/* GT PSP EBOOT 0x002362cc - global getter at 0x004f27a0 */
#include "c1_core.h"

extern u32 g_004f27a0;

u32 core_trivial_002362cc(void)
{
    return g_004f27a0;
}
