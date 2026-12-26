/* GT PSP EBOOT 0x0028c35c - read global word at 0x004fb600. */
#include "c2_trivial.h"

extern u32 c2_global_004fb600;

u32 c2_trivial_global_get_0028c35c(void)
{
    return c2_global_004fb600;
}
