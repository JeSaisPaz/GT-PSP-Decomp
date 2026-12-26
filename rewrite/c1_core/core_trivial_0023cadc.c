/* GT PSP EBOOT 0x0023cadc - global getter at 0x004f2860 */
#include "c1_core.h"

extern u32 g_004f2860;

u32 core_trivial_0023cadc(void)
{
    return g_004f2860;
}
