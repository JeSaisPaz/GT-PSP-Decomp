/* GT PSP EBOOT 0x0033012c - read global word at 0x004dcda0. */
#include "c2_trivial.h"

extern u32 c2_global_004dcda0;

u32 c2_trivial_global_get_0033012c(void)
{
    return c2_global_004dcda0;
}
