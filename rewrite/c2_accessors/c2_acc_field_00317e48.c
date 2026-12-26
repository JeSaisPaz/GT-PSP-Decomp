/* GT PSP EBOOT 0x00317e48 - read word member at +0x78. */
#include "c2_accessors.h"

u32 c2_acc_field_00317e48(C2AccU32_0078 *self)
{
    return self->value;
}
