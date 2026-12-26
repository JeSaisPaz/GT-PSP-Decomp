/* GT PSP EBOOT 0x00438b04 - stores the field at +0x24 */
#include "r8u_leaves.h"

void r8u_set_u32_24_00438b04(R8uViewU32At24 *self, u32 value)
{
    self->f_24 = value;
}
