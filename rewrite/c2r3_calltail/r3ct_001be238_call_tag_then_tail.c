/* GT PSP EBOOT 0x001be238 - copy the class tag into the holder, then tail-call 0x001be18c. */
#include "c2r3_calltail.h"
u32 r3ct_001be238_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0020bd20(self, tag_004f2ed8);
    return fn_001be18c(self, argument);
}
