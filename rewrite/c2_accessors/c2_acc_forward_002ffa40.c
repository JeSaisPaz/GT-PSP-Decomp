/* GT PSP EBOOT 0x002ffa40 - forward member at +0x0 to 0x002fd57c. */
#include "c2_accessors.h"

void c2_acc_forward_002ffa40(C2AccU32_0000 *self, u32 a1)
{
    c2_callee_002fd57c(self->value, a1);
}
