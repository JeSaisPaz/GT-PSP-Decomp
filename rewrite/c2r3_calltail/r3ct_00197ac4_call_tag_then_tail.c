/* GT PSP EBOOT 0x00197ac4 - copy the class tag into the holder, then tail-call 0x001979d8. */
#include "c2r3_calltail.h"
u32 r3ct_00197ac4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0016fd98(self, tag_004f2ed8);
    return fn_001979d8(self, argument);
}
