/* GT PSP EBOOT 0x001d0cac - static init store. */
#include "c2r3_static.h"
u32 r3st_001d0cac_static_init(void)
{
    u32 value = fn_0028e12c();
    slot_004f1170 = value;
    return value;
}
