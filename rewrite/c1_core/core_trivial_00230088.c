/* GT PSP EBOOT 0x00230088 - global getter at 0x004f26d8 */
#include "c1_core.h"

extern u32 g_004f26d8;

u32 core_trivial_00230088(void)
{
    return g_004f26d8;
}
