/* GT PSP EBOOT 0x002d1ebc - clear two adjacent words. */
#include "r6_scene.h"

void r6_scene_clear_pair(R6ScenePair *self)
{
    self->field_04 = 0;
    self->field_00 = 0;
}
