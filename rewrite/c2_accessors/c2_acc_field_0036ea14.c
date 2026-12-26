/* GT PSP EBOOT 0x0036ea14 - read word member at +0x4d0. */
#include "c2_accessors.h"

u32 c2_acc_field_0036ea14(C2AccU32_04d0 *self)
{
    return self->value;
}
