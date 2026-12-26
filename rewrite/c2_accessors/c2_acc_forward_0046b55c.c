/* GT PSP EBOOT 0x0046b55c - forward member at +0x20 to 0x0037407c. */
#include "c2_accessors.h"

u32 c2_acc_forward_0046b55c(C2AccMemberPtr_0020 *self)
{
    return c2_callee_0037407c(GT_LOAD_P(void, self->value));
}
