/* GT PSP EBOOT 0x00438afc - reads the field at +0x24 */
#include "r8u_leaves.h"

u32 r8u_get_u32_24_00438afc(const R8uViewU32At24 *self)
{
    return self->f_24;
}
