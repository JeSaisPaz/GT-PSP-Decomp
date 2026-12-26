/* GT PSP EBOOT 0x001907c4 - read the word at +0x118 under the heap lock. */
#include "c2r3_locks.h"

u32 r3lck_001907c4_locked_read(R3LockedObject *owner)
{
    u32 value;
    r3_mutex_lock_003304e0(r3_lock_mutex_004f0470);
    value = owner->word_118;
    r3_mutex_unlock_0033057c(r3_lock_mutex_004f0470);
    return value;
}
