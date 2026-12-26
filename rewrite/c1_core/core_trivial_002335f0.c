/* GT PSP EBOOT 0x002335f0 - global getter at 0x004f272c */
#include "c1_core.h"

extern u32 g_004f272c;

u32 core_trivial_002335f0(void)
{
    return g_004f272c;
}
