/* GT PSP EBOOT 0x001858dc - call 0x00165190 with the class tag then forward to 0x00185620. */
#include "c2r3_calltail.h"
u32 r3ct_001858dc_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00165190(self, tag_004f2ed8);
    return fn_00185620(self, argument);
}
