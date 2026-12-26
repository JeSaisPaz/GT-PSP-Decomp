/* GT PSP EBOOT 0x0031bda4 - clear words +4 and +8. */
#include "r6_scene.h"

void r6_scene_clear_pair_04_08(R6SceneThreePtr *self)
{
    self->field_08 = 0;
    self->field_04 = 0;
}
