/* GT PSP EBOOT 0x0018e860 - copy the class tag into the holder, then tail-call 0x0018e754. */
#include "c2r3_calltail.h"
u32 r3ct_0018e860_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00209868(self, tag_004f2ed8);
    return fn_0018e754(self, argument);
}
