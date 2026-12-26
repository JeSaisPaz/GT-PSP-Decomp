/* GT PSP EBOOT 0x001d1464 - static init store. */
#include "c2r3_static.h"
u32 r3st_001d1464_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f11a8 = value;
    return value;
}
