/* GT PSP EBOOT 0x001a48c4 - static init store. */
#include "c2r3_static.h"
u32 r3st_001a48c4_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f09d4 = value;
    return value;
}
