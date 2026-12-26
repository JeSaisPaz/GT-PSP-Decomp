/* GT PSP EBOOT 0x00305804 - forward member at +0x0 to 0x00305320. */
#include "c2_accessors.h"

void c2_acc_forward_00305804(C2AccU32_0000 *self)
{
    c2_callee_00305320(self->value);
}
