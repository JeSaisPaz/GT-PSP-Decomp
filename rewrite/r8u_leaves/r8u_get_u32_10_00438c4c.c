/* GT PSP EBOOT 0x00438c4c - reads the field at +0x10 */
#include "r8u_leaves.h"

u32 r8u_get_u32_10_00438c4c(const R8uViewU32At10 *self)
{
    return self->f_10;
}
