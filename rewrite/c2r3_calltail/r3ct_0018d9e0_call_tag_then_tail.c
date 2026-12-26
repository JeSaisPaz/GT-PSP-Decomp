/* GT PSP EBOOT 0x0018d9e0 - copy the class tag into the holder, then tail-call 0x0018d8f4. */
#include "c2r3_calltail.h"
u32 r3ct_0018d9e0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00272ab4(self, tag_004f2ed8);
    return fn_0018d8f4(self, argument);
}
