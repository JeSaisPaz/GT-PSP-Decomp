/* GT PSP EBOOT 0x0044e32c - stores the field at +0x3d */
#include "r8u_leaves.h"

void r8u_set_u8_3d_0044e32c(R8uViewU8At3d *self, u8 value)
{
    self->f_3d = value;
}
