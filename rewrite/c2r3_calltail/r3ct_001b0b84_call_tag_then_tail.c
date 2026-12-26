/* GT PSP EBOOT 0x001b0b84 - copy the class tag into the holder, then tail-call 0x001b0ad8. */
#include "c2r3_calltail.h"
u32 r3ct_001b0b84_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001dd19c(self, tag_004f2ed8);
    return fn_001b0ad8(self, argument);
}
