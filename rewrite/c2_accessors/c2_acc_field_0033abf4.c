/* GT PSP EBOOT 0x0033abf4 - read word member at +0x28. */
#include "c2_accessors.h"

u32 c2_acc_field_0033abf4(C2AccU32_0028 *self)
{
    return self->value;
}
