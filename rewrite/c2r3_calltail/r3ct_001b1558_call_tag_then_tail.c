/* GT PSP EBOOT 0x001b1558 - copy the class tag into the holder, then tail-call 0x001b144c. */
#include "c2r3_calltail.h"
u32 r3ct_001b1558_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001fbc94(self, tag_004f2ed8);
    return fn_001b144c(self, argument);
}
