/* GT PSP EBOOT 0x00199f28 - copy the class tag into the holder, then tail-call 0x00199cb4. */
#include "c2r3_calltail.h"
u32 r3ct_00199f28_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0019e74c(self, tag_004f2ed8);
    return fn_00199cb4(self, argument);
}
