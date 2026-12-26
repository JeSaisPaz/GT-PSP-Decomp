/* GT PSP EBOOT 0x002be42c - read word member at +0x18. */
#include "c2_accessors.h"

u32 c2_acc_field_002be42c(C2AccU32_0018 *self)
{
    return self->value;
}
