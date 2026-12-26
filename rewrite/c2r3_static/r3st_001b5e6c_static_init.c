/* GT PSP EBOOT 0x001b5e6c - static init store. */
#include "c2r3_static.h"
u32 r3st_001b5e6c_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f0cb8 = value;
    return value;
}
