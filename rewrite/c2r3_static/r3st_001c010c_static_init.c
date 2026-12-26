/* GT PSP EBOOT 0x001c010c - static init store. */
#include "c2r3_static.h"
u32 r3st_001c010c_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f0e78 = value;
    return value;
}
