/* GT PSP EBOOT 0x001c00ac - static init store. */
#include "c2r3_static.h"
u32 r3st_001c00ac_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f0e90 = value;
    return value;
}
