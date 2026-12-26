/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x0018f60c..0x001a65a0 - read a linked node or word under its heap lock. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_LOCKS_H
#define C2R3_LOCKS_H
#include "../include/gt_types.h"

typedef struct R3LinkedNode { u8 pad_000[4]; u32 active_04; } R3LinkedNode;
typedef struct R3LockedObject {
    u8 pad_000[0x40];
    GT_PTR32(R3LinkedNode) link_040;
    GT_PTR32(R3LinkedNode) link_044;
    GT_PTR32(R3LinkedNode) link_048;
    u8 pad_04c[4];
    GT_PTR32(R3LinkedNode) link_050;
    GT_PTR32(R3LinkedNode) link_054;
    u8 pad_058[0xc0];
    u32 word_118;
    u32 word_11c;
    u8 pad_120[0x18];
    GT_PTR32(R3LinkedNode) link_138;
    u8 pad_13c[8];
    GT_PTR32(R3LinkedNode) link_144;
} R3LockedObject;
extern void r3_mutex_lock_003304e0(u8 *mutex);
extern void r3_mutex_unlock_0033057c(u8 *mutex);
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3LockedObject, link_040) == 0x40, "link_040");
_Static_assert(offsetof(R3LockedObject, link_044) == 0x44, "link_044");
_Static_assert(offsetof(R3LockedObject, link_048) == 0x48, "link_048");
_Static_assert(offsetof(R3LockedObject, link_050) == 0x50, "link_050");
_Static_assert(offsetof(R3LockedObject, link_054) == 0x54, "link_054");
_Static_assert(offsetof(R3LockedObject, word_118) == 0x118, "word_118");
_Static_assert(offsetof(R3LockedObject, word_11c) == 0x11c, "word_11c");
_Static_assert(offsetof(R3LockedObject, link_138) == 0x138, "link_138");
_Static_assert(offsetof(R3LockedObject, link_144) == 0x144, "link_144");
#endif
_Static_assert(offsetof(R3LinkedNode, active_04) == 4, "R3LinkedNode active_04");
extern u8 r3_lock_mutex_004f042c[];
extern u8 r3_lock_mutex_004f0470[];
extern u8 r3_lock_mutex_004f05fc[];
extern u8 r3_lock_mutex_004f0acc[];
R3LinkedNode *r3lck_0018f60c_linked_under_lock(R3LockedObject *owner);
u32 r3lck_001907c4_locked_read(R3LockedObject *owner);
u32 r3lck_00190810_locked_read(R3LockedObject *owner);
u32 r3lck_0019085c_locked_read(R3LockedObject *owner);
u32 r3lck_001908a8_locked_read(R3LockedObject *owner);
R3LinkedNode *r3lck_00195970_linked_under_lock(R3LockedObject *owner);
R3LinkedNode *r3lck_001a648c_linked_under_lock(R3LockedObject *owner);
R3LinkedNode *r3lck_001a64e8_linked_under_lock(R3LockedObject *owner);
R3LinkedNode *r3lck_001a6544_linked_under_lock(R3LockedObject *owner);
R3LinkedNode *r3lck_001a65a0_linked_under_lock(R3LockedObject *owner);
R3LinkedNode *r3lck_001a65fc_linked_under_lock(R3LockedObject *owner);

#endif
