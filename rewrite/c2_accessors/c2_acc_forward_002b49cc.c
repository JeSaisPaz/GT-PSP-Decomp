/* GT PSP EBOOT 0x002b49cc - forward member at +0x0 to 0x002cd740. */
#include "c2_accessors.h"

void c2_acc_forward_002b49cc(C2AccU32_0000 *self, float a, float b, float c)
{
    c2_callee_002cd740(a, b, c, gt_ptr_from_u32(self->value));
}
