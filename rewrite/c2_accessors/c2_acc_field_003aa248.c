/* GT PSP EBOOT 0x003aa248 - read word member at +0x0. */
#include "c2_accessors.h"

u32 c2_acc_field_003aa248(C2AccU32_0000 *self)
{
    return self->value;
}
