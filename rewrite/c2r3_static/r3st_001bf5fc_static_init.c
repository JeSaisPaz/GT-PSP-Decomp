/* GT PSP EBOOT 0x001bf5fc - static init store. */
#include "c2r3_static.h"
u32 r3st_001bf5fc_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f0e40 = value;
    return value;
}
