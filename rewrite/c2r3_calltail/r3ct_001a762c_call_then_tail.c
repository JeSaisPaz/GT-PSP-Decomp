/* GT PSP EBOOT 0x001a762c - call 0x00272ab4 with the class tag then forward to 0x001a72c4. */
#include "c2r3_calltail.h"
u32 r3ct_001a762c_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00272ab4(self, tag_004f2ed8);
    return fn_001a72c4(self, argument);
}
