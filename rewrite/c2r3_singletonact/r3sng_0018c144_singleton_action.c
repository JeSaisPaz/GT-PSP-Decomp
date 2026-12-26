/* GT PSP EBOOT 0x0018c144 - obtain the singleton, fail on null, run its action and release the guard. */
#include "c2r3_singletonact.h"

u32 r3sng_0018c144_singleton_action(u32 value1, void *object2)
{
  (void) value1;
    R3SingletonSlot guard;
    R3SingletonObject *object;

    r3_sing_getter_0018a170(&guard, object2);
    object = GT_LOAD_P(R3SingletonObject, guard.object_00);
    if (object == 0)
        r3_sing_assert_00257b7c(r3_sing_message_0049fcb8);
    r3_sing_action_0018c00c(object);
    return r3_sing_release_002579ec(&guard);
}
