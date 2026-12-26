/* GT PSP EBOOT 0x002d57cc - read global word at 0x0053c5dc. */
#include "c2_trivial.h"

extern u32 c2_global_0053c5dc;

u32 c2_trivial_global_get_002d57cc(void)
{
    return c2_global_0053c5dc;
}
