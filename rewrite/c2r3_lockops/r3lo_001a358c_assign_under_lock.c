/* GT PSP EBOOT 0x001a358c - assign the source slot to member +0x20 under the heap lock. */
#include "c2r3_lockops.h"

u32 r3lo_001a358c_assign_under_lock(R3LockRefOwner *self, const R3LockRef *source)
{
    r3_lockop_lock_003304e0(r3_lockop_mutex_004f0994);
    if (&self->member_20 != source)
        r3_lockop_assign_00257ad8(&self->member_20, GT_LOAD_P(R3LockObject, source->object_00));
    return r3_lockop_unlock_0033057c(r3_lockop_mutex_004f0994);
}
