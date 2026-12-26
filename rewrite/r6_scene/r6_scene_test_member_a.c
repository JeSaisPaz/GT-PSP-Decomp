/* GT PSP EBOOT 0x002f6478 - test a member at +0x2c of the object. */
#include "r6_scene.h"

typedef struct R6SceneMemberObj {
    u8 pad_000[0x2c];
    u32 member_2c;
} R6SceneMemberObj;

_Static_assert(__builtin_offsetof(R6SceneMemberObj, member_2c) == 0x2c, "member 2c");

extern int r6_scene_fn_0034e9c8(void *member);

u32 r6_scene_test_member_a(R6SceneMemberObj *self);

u32 r6_scene_test_member_a(R6SceneMemberObj *self)
{
    return r6_scene_fn_0034e9c8(&self->member_2c) != 0;
}
