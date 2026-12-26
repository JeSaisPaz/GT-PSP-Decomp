/* GT PSP EBOOT 0x001c966c - call 0x0019137c with the class tag then forward to 0x001c9580. */
#include "c2r3_calltail.h"
u32 r3ct_001c966c_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_0019137c(self, tag_004f2ed8);
    return fn_001c9580(self, argument);
}
