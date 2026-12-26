/* GT PSP EBOOT 0x0035d664 - forward member at +0x0 to 0x0037431c. */
#include "c2_accessors.h"

u32 c2_acc_forward_0035d664(C2AccU32_0000 *self)
{
    return c2_callee_0037431c(self->value);
}
