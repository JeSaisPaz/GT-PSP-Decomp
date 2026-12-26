/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x001a2fcc..0x001a358c - reference-slot copy and swap under the heap lock 0x004f0994.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_LOCKOPS_H
#define C2R3_LOCKOPS_H
#include "../include/gt_types.h"

typedef struct R3LockObject R3LockObject;
typedef struct R3LockRef { GT_PTR32(R3LockObject) object_00; } R3LockRef;
typedef struct R3LockRefOwner {
    u8 pad_000[0x20];
    R3LockRef member_20;
    R3LockRef member_24;
} R3LockRefOwner;
typedef struct R3LockSource {
    u8 pad_000[0x20];
    R3LockRef member_20;
    R3LockRef member_24;
} R3LockSource;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3LockRef) == 4, "R3LockRef size");
_Static_assert(offsetof(R3LockRefOwner, member_20) == 0x20, "R3LockRefOwner member_20");
_Static_assert(offsetof(R3LockRefOwner, member_24) == 0x24, "R3LockRefOwner member_24");
_Static_assert(offsetof(R3LockSource, member_20) == 0x20, "R3LockSource member_20");
_Static_assert(offsetof(R3LockSource, member_24) == 0x24, "R3LockSource member_24");
#endif
extern u8 r3_lockop_mutex_004f0994[];
extern void r3_lockop_lock_003304e0(u8 *mutex);
extern u32 r3_lockop_unlock_0033057c(u8 *mutex);
extern void r3_lockop_copy_0020bd38(R3LockRef *destination, R3LockRef *source);
extern void r3_lockop_assign_00257ad8(R3LockRef *destination, R3LockObject *object);

R3LockRef *r3lo_001a2fcc_locked_call_returning_self(R3LockRef *self, R3LockSource *source);
R3LockRef *r3lo_001a3024_locked_call_returning_self(R3LockRef *self, R3LockSource *source);
u32 r3lo_001a307c_assign_under_lock(R3LockRefOwner *self, const R3LockRef *source);
u32 r3lo_001a358c_assign_under_lock(R3LockRefOwner *self, const R3LockRef *source);
#endif
