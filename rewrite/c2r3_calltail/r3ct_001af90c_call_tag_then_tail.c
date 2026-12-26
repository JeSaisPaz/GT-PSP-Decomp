/* GT PSP EBOOT 0x001af90c - copy the class tag into the holder, then tail-call 0x001af744. */
#include "c2r3_calltail.h"
u32 r3ct_001af90c_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_001fd3d0(self, tag_004f2ed8);
    return fn_001af744(self, argument);
}
