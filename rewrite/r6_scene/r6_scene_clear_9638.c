/* GT PSP EBOOT 0x0032b44c - set the two sentinel words at +0x9638 to -1. */
#include "r6_scene.h"

void r6_scene_clear_9638(R6SceneBigObj9638 *self)
{
    self->field_9638 = 0xffffffffu;
    self->field_963c = 0xffffffffu;
}
