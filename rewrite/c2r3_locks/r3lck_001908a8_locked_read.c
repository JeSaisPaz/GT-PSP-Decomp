/* GT PSP EBOOT 0x001908a8 - read the word at +0x11c under the heap lock. */
#include "c2r3_locks.h"

u32 r3lck_001908a8_locked_read(R3LockedObject *owner)
{
    u32 value;
    r3_mutex_lock_003304e0(r3_lock_mutex_004f0470);
    value = owner->word_11c;
    r3_mutex_unlock_0033057c(r3_lock_mutex_004f0470);
    return value;
}
