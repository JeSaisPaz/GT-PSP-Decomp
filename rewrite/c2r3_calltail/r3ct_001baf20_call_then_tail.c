/* GT PSP EBOOT 0x001baf20 - call 0x001dd19c with the class tag then forward to 0x001bada0. */
#include "c2r3_calltail.h"
u32 r3ct_001baf20_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001dd19c(self, tag_004f2ed8);
    return fn_001bada0(self, argument);
}
