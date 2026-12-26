/* GT PSP EBOOT 0x0018f234 - global getter at 0x004f03f4 */
#include "c1_core.h"

extern u32 g_004f03f4;

u32 core_trivial_0018f234(void)
{
    return g_004f03f4;
}
