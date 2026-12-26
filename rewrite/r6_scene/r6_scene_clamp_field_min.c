/* GT PSP EBOOT 0x002cd1c4 - clamp the field at +4 up to the limit at +0x18. */
#include "r6_scene.h"

void r6_scene_clamp_field_min(R6SceneFloatPair *self)
{
    float value = self->field_04;

    if (!(value < self->field_18))
        value = self->field_18;
    self->field_04 = value;
}
