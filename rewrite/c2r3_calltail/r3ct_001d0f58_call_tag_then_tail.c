/* GT PSP EBOOT 0x001d0f58 - copy the class tag into the holder, then tail-call 0x001d0eac. */
#include "c2r3_calltail.h"
u32 r3ct_001d0f58_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001fb120(self, tag_004f2ed8);
    return fn_001d0eac(self, argument);
}
