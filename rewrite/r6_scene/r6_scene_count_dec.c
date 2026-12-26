/* GT PSP EBOOT 0x002f30b4 - decrement the unsigned halfword at +0x14. */
#include "r6_scene.h"

void r6_scene_count_dec(R6SceneHalfObj *self)
{
    self->field_14 = (u16)(self->field_14 - 1u);
}
