/* GT PSP EBOOT 0x00317e40 - read word member at +0x30. */
#include "c2_accessors.h"

u32 c2_acc_field_00317e40(C2AccU32_0030 *self)
{
    return self->value;
}
