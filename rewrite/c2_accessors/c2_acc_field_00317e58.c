/* GT PSP EBOOT 0x00317e58 - read word member at +0x7c. */
#include "c2_accessors.h"

u32 c2_acc_field_00317e58(C2AccU32_007c *self)
{
    return self->value;
}
