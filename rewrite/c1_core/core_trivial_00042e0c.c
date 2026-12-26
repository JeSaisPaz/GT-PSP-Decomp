/* GT PSP EBOOT 0x00042e0c - global getter at 0x004deca8 */
#include "c1_core.h"

extern u32 g_004deca8;

u32 core_trivial_00042e0c(void)
{
    return g_004deca8;
}
