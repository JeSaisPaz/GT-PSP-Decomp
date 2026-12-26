/* GT PSP EBOOT 0x00226110 - global getter at 0x004f2580 */
#include "c1_core.h"

extern u32 g_004f2580;

u32 core_trivial_00226110(void)
{
    return g_004f2580;
}
