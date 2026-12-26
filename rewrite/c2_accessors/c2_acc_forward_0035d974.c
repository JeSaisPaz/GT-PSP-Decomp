/* GT PSP EBOOT 0x0035d974 - forward member at +0x0 to 0x0037407c. */
#include "c2_accessors.h"

u32 c2_acc_forward_0035d974(C2AccMemberPtr_0000 *self)
{
    return c2_callee_0037407c(GT_LOAD_P(void, self->value));
}
