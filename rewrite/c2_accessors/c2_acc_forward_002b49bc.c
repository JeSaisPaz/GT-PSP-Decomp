/* GT PSP EBOOT 0x002b49bc - forward member at +0x0 to 0x002cd660. */
#include "c2_accessors.h"

void c2_acc_forward_002b49bc(C2AccU32_0000 *self)
{
    c2_callee_002cd660(self->value);
}
