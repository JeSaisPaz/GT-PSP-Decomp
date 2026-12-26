/* GT PSP EBOOT 0x0036ea24 - read word member at +0x4d4. */
#include "c2_accessors.h"

u32 c2_acc_field_0036ea24(C2AccU32_04d4 *self)
{
    return self->value;
}
