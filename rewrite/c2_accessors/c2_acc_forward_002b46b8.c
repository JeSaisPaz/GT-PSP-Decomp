/* GT PSP EBOOT 0x002b46b8 - forward member at +0x0 to 0x002ceb50. */
#include "c2_accessors.h"

u32 c2_acc_forward_002b46b8(C2AccU32_0000 *self, float value)
{
    return c2_callee_002ceb50(value, self->value);
}
