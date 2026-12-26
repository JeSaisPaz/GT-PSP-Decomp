/* GT PSP EBOOT 0x001b6224 - call 0x001f9ab0 with the class tag then forward to 0x001b6138. */
#include "c2r3_calltail.h"
u32 r3ct_001b6224_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001f9ab0(self, tag_004f2ed8);
    return fn_001b6138(self, argument);
}
