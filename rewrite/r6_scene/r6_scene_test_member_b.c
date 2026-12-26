/* GT PSP EBOOT 0x002f6498 - test the member at +0x2c through 0x34ea48. */
#include "r6_scene.h"

typedef struct R6SceneMemberObjB {
    u8 pad_000[0x2c];
    u32 member_2c;
} R6SceneMemberObjB;

_Static_assert(__builtin_offsetof(R6SceneMemberObjB, member_2c) == 0x2c, "member b 2c");

extern int r6_scene_fn_0034ea48(void *member);

u32 r6_scene_test_member_b(R6SceneMemberObjB *self);

u32 r6_scene_test_member_b(R6SceneMemberObjB *self)
{
    return r6_scene_fn_0034ea48(&self->member_2c) != 0;
}
