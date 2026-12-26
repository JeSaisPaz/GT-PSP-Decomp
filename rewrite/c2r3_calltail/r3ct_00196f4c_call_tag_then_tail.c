/* GT PSP EBOOT 0x00196f4c - copy the class tag into the holder, then tail-call 0x00196ea0. */
#include "c2r3_calltail.h"
u32 r3ct_00196f4c_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001908f4(self, tag_004f2ed8);
    return fn_00196ea0(self, argument);
}
