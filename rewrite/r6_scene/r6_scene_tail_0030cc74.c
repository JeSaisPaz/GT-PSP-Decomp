/* GT PSP EBOOT 0x00309f0c - forward the +0x38 pointer and self to 0x30cc74. */
#include "r6_scene.h"

void r6_scene_tail_0030cc74(R6SceneTailObj38 *self)
{
    r6_scene_fn_0030cc74(GT_LOAD_P(void, self->ptr), self);
}
