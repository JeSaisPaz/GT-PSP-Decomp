/* GT PSP EBOOT 0x002b49c4 - forward member at +0x0 to 0x002cd990. */
#include "c2_accessors.h"

void c2_acc_forward_002b49c4(C2AccU32_0000 *self, float a, float b, float c)
{
    c2_callee_002cd990(a, b, c, gt_ptr_from_u32(self->value));
}
