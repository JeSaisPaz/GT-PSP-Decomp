/* GT PSP EBOOT 0x00441d84 - read word member at +0x0. */
#include "c2_accessors.h"

u32 c2_acc_field_00441d84(C2AccU32_0000 *self)
{
    return self->value;
}
