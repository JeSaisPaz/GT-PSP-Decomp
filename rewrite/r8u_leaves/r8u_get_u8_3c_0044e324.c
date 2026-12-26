/* GT PSP EBOOT 0x0044e324 - reads the field at +0x3c */
#include "r8u_leaves.h"

u32 r8u_get_u8_3c_0044e324(const R8uViewU8At3c *self)
{
    return (u8) (self->f_3c);
}
