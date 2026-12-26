/* GT PSP EBOOT 0x002c6ffc - forward member at +0x0 to 0x002c6eb0. */
#include "c2_accessors.h"

u32 c2_acc_forward_002c6ffc(C2AccU32_0000 *self, u32 a1, void * a2)
{
    return c2_callee_002c6eb0(self->value, a1, a2);
}
