/* GT PSP EBOOT 0x001a2b74 - copy the class tag into the holder, then tail-call 0x001a2a88. */
#include "c2r3_calltail.h"
u32 r3ct_001a2b74_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00272ab4(self, tag_004f2ed8);
    return fn_001a2a88(self, argument);
}
