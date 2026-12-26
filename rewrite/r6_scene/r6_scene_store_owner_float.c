/* GT PSP EBOOT 0x002cdd20 - store a float through the pointer held at +0x29c. */
#include "r6_scene.h"

void r6_scene_store_owner_float(R6SceneOwner *self, float value)
{
    *GT_LOAD_P(float, self->field_29c) = value;
}
