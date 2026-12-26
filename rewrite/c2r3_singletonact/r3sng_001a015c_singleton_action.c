/* GT PSP EBOOT 0x001a015c - obtain the singleton, fail on null, run its action and release the guard. */
#include "c2r3_singletonact.h"

u32 r3sng_001a015c_singleton_action(u32 value1, void *object2)
{
  (void) value1;
    R3SingletonSlot guard;
    R3SingletonObject *object;

    r3_sing_getter_0019f54c(&guard, object2);
    object = GT_LOAD_P(R3SingletonObject, guard.object_00);
    if (object == 0)
        r3_sing_assert_00257b7c(r3_sing_message_004a0d28);
    r3_sing_action_001a0070(object);
    return r3_sing_release_002579ec(&guard);
}
