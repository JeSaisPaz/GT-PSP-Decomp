/* GT PSP EBOOT 0x00013988 - clear the lock state words at offsets +0x08, +0x0c and +0x10. */
#include "r1_core.h"

void wrap_scekernellocklw_callee(GtCoreLockState *state)
{
    state->field_10 = 0u;
    state->field_08 = 0u;
    state->field_0c = 0u;
}
