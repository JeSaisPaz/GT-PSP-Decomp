/* GT PSP EBOOT 0x002f66ac - test the member at +0x2c through 0x34ed24. */
#include "r6_scene.h"

typedef struct R6SceneMemberObjC {
    u8 pad_000[0x2c];
    u32 member_2c;
} R6SceneMemberObjC;

_Static_assert(__builtin_offsetof(R6SceneMemberObjC, member_2c) == 0x2c, "member c 2c");

extern int r6_scene_fn_0034ed24(void *member);

u32 r6_scene_test_member_c(R6SceneMemberObjC *self);

u32 r6_scene_test_member_c(R6SceneMemberObjC *self)
{
    return r6_scene_fn_0034ed24(&self->member_2c) != 0;
}
