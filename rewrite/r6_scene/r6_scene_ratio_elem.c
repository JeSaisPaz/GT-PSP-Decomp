/* GT PSP EBOOT 0x002f0b0c - field_14 divided by field_00. */
#include "r6_scene.h"

float r6_scene_ratio_elem(R6SceneRatioElem *self)
{
    return self->field_14 / self->field_00;
}
