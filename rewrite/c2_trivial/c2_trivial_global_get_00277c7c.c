/* GT PSP EBOOT 0x00277c7c - read global word at 0x004fb448. */
#include "c2_trivial.h"

extern u32 c2_global_004fb448;

u32 c2_trivial_global_get_00277c7c(void)
{
    return c2_global_004fb448;
}
