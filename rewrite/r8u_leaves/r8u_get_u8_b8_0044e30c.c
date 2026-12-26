/* GT PSP EBOOT 0x0044e30c - reads the field at +0xb8 */
#include "r8u_leaves.h"

u32 r8u_get_u8_b8_0044e30c(const R8uViewU8Atb8 *self)
{
    return (u8) (self->f_b8);
}
