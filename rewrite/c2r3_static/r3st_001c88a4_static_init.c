/* GT PSP EBOOT 0x001c88a4 - static init store. */
#include "c2r3_static.h"
u32 r3st_001c88a4_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f0f8c = value;
    return value;
}
