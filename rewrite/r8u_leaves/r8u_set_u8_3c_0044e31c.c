/* GT PSP EBOOT 0x0044e31c - stores the field at +0x3c */
#include "r8u_leaves.h"

void r8u_set_u8_3c_0044e31c(R8uViewU8At3c *self, u8 value)
{
    self->f_3c = value;
}
