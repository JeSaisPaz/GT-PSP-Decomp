/* GT PSP EBOOT 0x002eddc8 - forward member at +0x4 to 0x002edc40. */
#include "c2_accessors.h"

void c2_acc_forward_002eddc8(C2AccU32_0004 *self, u32 a1, u32 a2)
{
    c2_callee_002edc40(self->value, a1, a2);
}
