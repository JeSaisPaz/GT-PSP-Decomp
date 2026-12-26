/* GT PSP EBOOT 0x001a2fcc - copy the source's +0x20 slot into the destination under the heap lock, returning it. */
#include "c2r3_lockops.h"

R3LockRef *r3lo_001a2fcc_locked_call_returning_self(R3LockRef *self, R3LockSource *source)
{
    r3_lockop_lock_003304e0(r3_lockop_mutex_004f0994);
    r3_lockop_copy_0020bd38(self, &source->member_20);
    r3_lockop_unlock_0033057c(r3_lockop_mutex_004f0994);
    return self;
}
