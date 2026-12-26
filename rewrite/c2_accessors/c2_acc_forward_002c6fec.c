/* GT PSP EBOOT 0x002c6fec - forward member at +0x0 to 0x002c65d4. */
#include "c2_accessors.h"

u32 c2_acc_forward_002c6fec(C2AccU32_0000 *self, u32 a1)
{
    return c2_callee_002c65d4(self->value, a1);
}
