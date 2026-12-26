/* GT PSP EBOOT 0x00439024 - stores the field at +0x14 */
#include "r8u_leaves.h"

void r8u_set_u32_14_00439024(R8uViewU32At14 *self, u32 value)
{
    self->f_14 = value;
}
