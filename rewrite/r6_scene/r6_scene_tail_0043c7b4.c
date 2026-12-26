/* GT PSP EBOOT 0x002f370c - forward arg and self+4 to 0x43c7b4. */
#include "r6_scene.h"

void r6_scene_tail_0043c7b4(R6SceneTailObj04 *self, void *arg)
{
    r6_scene_fn_0043c7b4(arg, &self->field_04);
}
