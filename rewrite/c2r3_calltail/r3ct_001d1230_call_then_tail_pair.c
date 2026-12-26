/* GT PSP EBOOT 0x001d1230 - call 0x001d1e8c with the class tag then forward to 0x001d1184. */
#include "c2r3_calltail.h"
u32 r3ct_001d1230_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001d1e8c(self, tag_004f2ed8);
    return fn_001d1184(self, argument);
}
