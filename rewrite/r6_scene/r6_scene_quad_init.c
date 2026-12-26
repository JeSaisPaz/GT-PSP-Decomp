/* GT PSP EBOOT 0x002ef22c - initialise the four quad fields from the float inputs. */
#include "r6_scene.h"

void r6_scene_quad_init(R6SceneQuad *self, float x, float y, float z, float w)
{
    self->field_10 = w * -2.0f + 1.0f;
    self->field_04 = (x + x) - 1.0f;
    self->field_08 = y * -2.0f + 1.0f;
    self->field_0c = (z + z) - 1.0f;
}
