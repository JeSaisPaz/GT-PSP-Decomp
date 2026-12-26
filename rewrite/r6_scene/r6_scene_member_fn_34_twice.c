/* GT PSP EBOOT 0x002e1ba8 - call the member function at +0x34 twice with the object. */
#include "r6_scene.h"

void r6_scene_member_fn_34_twice(R6SceneMemberFn *self)
{
    GT_LOAD_FN(GtFn_R6SceneMemberFn_fn, self->fn)(self);
    GT_LOAD_FN(GtFn_R6SceneMemberFn_fn, self->fn)(self);
    __asm__ volatile("" ::: "memory");
}
