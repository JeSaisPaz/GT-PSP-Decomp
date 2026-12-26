/* GT PSP EBOOT 0x001925b0 - copy the class tag into the holder, then tail-call 0x001924c4. */
#include "c2r3_calltail.h"
u32 r3ct_001925b0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001908f4(self, tag_004f2ed8);
    return fn_001924c4(self, argument);
}
