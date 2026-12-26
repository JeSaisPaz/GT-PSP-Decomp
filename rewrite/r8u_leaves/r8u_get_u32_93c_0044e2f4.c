/* GT PSP EBOOT 0x0044e2f4 - reads the field at +0x93c */
#include "r8u_leaves.h"

u32 r8u_get_u32_93c_0044e2f4(const R8uViewU32At93c *self)
{
    return self->f_93c;
}
