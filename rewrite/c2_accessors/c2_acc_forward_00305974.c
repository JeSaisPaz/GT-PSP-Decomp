/* GT PSP EBOOT 0x00305974 - forward member at +0x0 to 0x00305354. */
#include "c2_accessors.h"

u8 * c2_acc_forward_00305974(C2AccU32_0000 *self)
{
    return c2_callee_00305354(self->value);
}
