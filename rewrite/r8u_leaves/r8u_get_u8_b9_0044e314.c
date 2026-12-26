/* GT PSP EBOOT 0x0044e314 - reads the field at +0xb9 */
#include "r8u_leaves.h"

u32 r8u_get_u8_b9_0044e314(const R8uViewU8Atb9 *self)
{
    return (u8) (self->f_b9);
}
