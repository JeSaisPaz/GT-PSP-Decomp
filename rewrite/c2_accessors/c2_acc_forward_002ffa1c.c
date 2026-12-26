/* GT PSP EBOOT 0x002ffa1c - forward member at +0x0 to 0x002fd62c. */
#include "c2_accessors.h"

void c2_acc_forward_002ffa1c(C2AccU32_0000 *self, u32 a1)
{
    c2_callee_002fd62c(self->value, a1);
}
