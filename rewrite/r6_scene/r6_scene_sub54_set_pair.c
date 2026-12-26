/* GT PSP EBOOT 0x00311b10 - store two words into the held +0x54 block. */
#include "r6_scene.h"

void r6_scene_sub54_set_pair(R6SceneSub54Obj *self, u32 a, u32 b)
{
    R6SceneStateBlock *block = GT_LOAD_P(R6SceneStateBlock, self->field_54);

    block->field_38 = b;
    block->field_34 = a;
}
