/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x0018c144..0x001a0d6c - obtain the singleton object, run its action, and release the guard. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SINGLETONACT_H
#define C2R3_SINGLETONACT_H
#include "../include/gt_types.h"

typedef struct R3SingletonObject R3SingletonObject;
typedef struct R3SingletonSlot { GT_PTR32(R3SingletonObject) object_00; u8 pad_04[12]; } R3SingletonSlot;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3SingletonSlot, object_00) == 0, "R3SingletonSlot object_00");
#endif
extern void r3_sing_assert_00257b7c(const char *message);
extern u32 r3_sing_release_002579ec(R3SingletonSlot *slot);
extern void r3_sing_getter_0018a170(R3SingletonSlot *guard, void *);
extern const char r3_sing_message_0049fcb8[];
extern void r3_sing_action_0018c00c(R3SingletonObject *object);
u32 r3sng_0018c144_singleton_action(u32 value1, void *object2);
extern void r3_sing_getter_0019f54c(R3SingletonSlot *guard, void *);
extern const char r3_sing_message_004a0d28[];
extern void r3_sing_action_001a0070(R3SingletonObject *object);
u32 r3sng_001a015c_singleton_action(u32 value1, void *object2);
extern void r3_sing_getter_0019f54c(R3SingletonSlot *guard, void *);
extern const char r3_sing_message_004a0d28[];
extern void r3_sing_action_001a0cbc(R3SingletonObject *object);
u32 r3sng_001a0d6c_singleton_action(u32 value1, void *object2);

#endif
