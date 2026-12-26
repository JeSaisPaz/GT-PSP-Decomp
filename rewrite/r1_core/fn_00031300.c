/* GT PSP EBOOT 0x00031300 - notify the subobject step with self live, then when the +0x60 flag word has 0x200 set clear the +0x78 override word. */
#include "r1_core.h"

void fn_00031300(GtFlagClearState *self)
{
    core_callee_0020c5b8(self);
    if ((self->flags_60 & 0x200u) != 0u)
        self->field_78 = 0u;
}
