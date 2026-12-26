/* GT PSP EBOOT 0x00442da4 - stores the field at +0xee */
#include "r8u_leaves.h"

void r8u_set_u16_ee_00442da4(R8uViewU16Atee *self, u16 value)
{
    self->f_ee = value;
}
