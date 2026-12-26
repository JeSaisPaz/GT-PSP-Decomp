/* GT PSP EBOOT 0x002c6fdc - forward member at +0x0 to 0x002c6c58. */
#include "c2_accessors.h"

u32 c2_acc_forward_002c6fdc(C2AccU32_0000 *self, u32 a1)
{
    return c2_callee_002c6c58(self->value, a1);
}
