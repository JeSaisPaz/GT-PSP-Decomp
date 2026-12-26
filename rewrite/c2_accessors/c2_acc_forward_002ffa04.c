/* GT PSP EBOOT 0x002ffa04 - forward member at +0x0 to 0x002fe5d4. */
#include "c2_accessors.h"

void c2_acc_forward_002ffa04(C2AccMemberPtr_0000 *self, u32 a1)
{
    c2_callee_002fe5d4(GT_LOAD_P(void, self->value), a1);
}
