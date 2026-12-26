/* GT PSP EBOOT 0x002bf37c - forward member at +0x0 to 0x002bf280. */
#include "c2_accessors.h"

void c2_acc_forward_002bf37c(C2AccU32_0000 *self, float value)
{
    c2_callee_002bf280(value, self->value);
}
