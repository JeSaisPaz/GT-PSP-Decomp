/* GT PSP EBOOT 0x001bfa94 - copy the class tag into the holder, then tail-call 0x001bf928. */
#include "c2r3_calltail.h"
u32 r3ct_001bfa94_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00161854(self, tag_004f2ed8);
    return fn_001bf928(self, argument);
}
