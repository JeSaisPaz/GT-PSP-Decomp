/* GT PSP EBOOT 0x003006b8 - forward member at +0x0 to 0x003004c0. */
#include "c2_accessors.h"

void c2_acc_forward_003006b8(C2AccU32_0000 *self, float a)
{
    c2_callee_003004c0(a, gt_ptr_from_u32(self->value));
}
