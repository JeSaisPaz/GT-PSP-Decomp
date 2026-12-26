/* GT PSP EBOOT 0x00195ad4 - copy the class tag into the holder, then tail-call 0x00195a28. */
#include "c2r3_calltail.h"
u32 r3ct_00195ad4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001f85d0(self, tag_004f2ed8);
    return fn_00195a28(self, argument);
}
