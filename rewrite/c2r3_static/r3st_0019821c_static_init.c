/* GT PSP EBOOT 0x0019821c - static init store. */
#include "c2r3_static.h"
u32 r3st_0019821c_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f06e0 = value;
    return value;
}
