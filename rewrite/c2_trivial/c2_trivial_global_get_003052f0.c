/* GT PSP EBOOT 0x003052f0 - read global word at 0x004dca28. */
#include "c2_trivial.h"

extern u32 c2_global_004dca28;

u32 c2_trivial_global_get_003052f0(void)
{
    return c2_global_004dca28;
}
