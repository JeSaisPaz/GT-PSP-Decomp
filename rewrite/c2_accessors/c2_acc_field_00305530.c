/* GT PSP EBOOT 0x00305530 - read word member at +0x24. */
#include "c2_accessors.h"

u32 c2_acc_field_00305530(C2AccU32_0024 *self)
{
    return self->value;
}
