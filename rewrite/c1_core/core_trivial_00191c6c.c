/* GT PSP EBOOT 0x00191c6c - global getter at 0x004f0518 */
#include "c1_core.h"

extern u32 g_004f0518;

u32 core_trivial_00191c6c(void)
{
    return g_004f0518;
}
