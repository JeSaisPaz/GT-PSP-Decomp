/* GT PSP EBOOT 0x00323460 - rewind the output stream cursor to its base. */
#include "r6_scene.h"

void r6_scene_out34_reset(R6SceneOut34 *self)
{
    self->field_3e = 0;
    self->field_38 = self->field_34;
    self->field_3c = 0;
}
