/* GT PSP EBOOT 0x001c6e00 - call 0x00209868 with the class tag then forward to 0x001c6cf4. */
#include "c2r3_calltail.h"
u32 r3ct_001c6e00_call_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00209868(self, tag_004f2ed8);
    return fn_001c6cf4(self, argument);
}
