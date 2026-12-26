/* GT PSP EBOOT 0x0036e6fc - read word member at +0x4e0. */
#include "c2_accessors.h"

u32 c2_acc_field_0036e6fc(C2AccU32_04e0 *self)
{
    return self->value;
}
