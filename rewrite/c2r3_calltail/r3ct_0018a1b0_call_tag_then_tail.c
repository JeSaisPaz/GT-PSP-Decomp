/* GT PSP EBOOT 0x0018a1b0 - copy the class tag into the holder, then tail-call 0x0018a0c4. */
#include "c2r3_calltail.h"
u32 r3ct_0018a1b0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0019137c(self, tag_004f2ed8);
    return fn_0018a0c4(self, argument);
}
