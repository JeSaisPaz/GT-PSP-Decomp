/* GT PSP EBOOT 0x00191594 - call 0x001908f4 with the class tag then forward to 0x001913b4. */
#include "c2r3_calltail.h"
u32 r3ct_00191594_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001908f4(self, tag_004f2ed8);
    return fn_001913b4(self, argument);
}
