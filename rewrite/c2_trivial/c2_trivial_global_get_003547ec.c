/* GT PSP EBOOT 0x003547ec - read global word at 0x00568e78. */
#include "c2_trivial.h"

extern u32 c2_global_00568e78;

u32 c2_trivial_global_get_003547ec(void)
{
    return c2_global_00568e78;
}
