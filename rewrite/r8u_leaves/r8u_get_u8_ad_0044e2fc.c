/* GT PSP EBOOT 0x0044e2fc - reads the field at +0xad */
#include "r8u_leaves.h"

u32 r8u_get_u8_ad_0044e2fc(const R8uViewU8Atad *self)
{
    return (u8) (self->f_ad);
}
