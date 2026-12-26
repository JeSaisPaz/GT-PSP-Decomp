/* GT PSP EBOOT 0x0044e334 - reads the field at +0x3d */
#include "r8u_leaves.h"

u32 r8u_get_u8_3d_0044e334(const R8uViewU8At3d *self)
{
    return (u8) (self->f_3d);
}
