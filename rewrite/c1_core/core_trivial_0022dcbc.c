/* GT PSP EBOOT 0x0022dcbc - global getter at 0x004f2684 */
#include "c1_core.h"

extern u32 g_004f2684;

u32 core_trivial_0022dcbc(void)
{
    return g_004f2684;
}
