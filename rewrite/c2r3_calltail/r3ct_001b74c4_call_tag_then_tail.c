/* GT PSP EBOOT 0x001b74c4 - copy the class tag into the holder, then tail-call 0x001b72fc. */
#include "c2r3_calltail.h"
u32 r3ct_001b74c4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_002780d8(self, tag_004f2ed8);
    return fn_001b72fc(self, argument);
}
