/* GT PSP EBOOT 0x0019f704 - call 0x0019e74c with the class tag then forward to 0x0019f4a0. */
#include "c2r3_calltail.h"
u32 r3ct_0019f704_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0019e74c(self, tag_004f2ed8);
    return fn_0019f4a0(self, argument);
}
