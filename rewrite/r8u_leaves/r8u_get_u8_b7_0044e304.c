/* GT PSP EBOOT 0x0044e304 - reads the field at +0xb7 */
#include "r8u_leaves.h"

u32 r8u_get_u8_b7_0044e304(const R8uViewU8Atb7 *self)
{
    return (u8) (self->f_b7);
}
