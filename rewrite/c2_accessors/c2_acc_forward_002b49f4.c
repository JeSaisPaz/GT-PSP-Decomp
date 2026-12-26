/* GT PSP EBOOT 0x002b49f4 - forward member at +0x0 to 0x002cda3c. */
#include "c2_accessors.h"

void c2_acc_forward_002b49f4(C2AccU32_0000 *self, u32 a1)
{
    c2_callee_002cda3c(self->value, a1);
}
