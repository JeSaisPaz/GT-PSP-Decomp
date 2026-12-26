/* GT PSP EBOOT 0x0002062c - global getter at 0x004deb34 */
#include "c1_core.h"

extern u32 g_004deb34;

u32 core_trivial_0002062c(void)
{
    return g_004deb34;
}
