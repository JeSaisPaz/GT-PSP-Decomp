/* GT PSP EBOOT 0x001a307c - assign the source slot to member +0x24 under the heap lock. */
#include "c2r3_lockops.h"

u32 r3lo_001a307c_assign_under_lock(R3LockRefOwner *self, const R3LockRef *source)
{
    r3_lockop_lock_003304e0(r3_lockop_mutex_004f0994);
    if (&self->member_24 != source)
        r3_lockop_assign_00257ad8(&self->member_24, GT_LOAD_P(R3LockObject, source->object_00));
    return r3_lockop_unlock_0033057c(r3_lockop_mutex_004f0994);
}
