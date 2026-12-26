/* GT PSP EBOOT 0x002180b0 - global getter at 0x004f2444 */
#include "c1_core.h"

extern u32 g_004f2444;

u32 core_trivial_002180b0(void)
{
    return g_004f2444;
}
