/* GT PSP EBOOT 0x00267ffc - read word member at +0x14. */
#include "c2_accessors.h"

u32 c2_acc_field_00267ffc(C2AccU32_0014 *self)
{
    return self->value;
}
