/* GT PSP EBOOT 0x001b56a0 - copy the class tag into the holder, then tail-call 0x001b55b4. */
#include "c2r3_calltail.h"
u32 r3ct_001b56a0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001b6c44(self, tag_004f2ed8);
    return fn_001b55b4(self, argument);
}
