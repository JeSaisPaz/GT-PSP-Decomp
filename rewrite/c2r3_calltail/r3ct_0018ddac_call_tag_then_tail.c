/* GT PSP EBOOT 0x0018ddac - copy the class tag into the holder, then tail-call 0x0018dca0. */
#include "c2r3_calltail.h"
u32 r3ct_0018ddac_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001fbc94(self, tag_004f2ed8);
    return fn_0018dca0(self, argument);
}
