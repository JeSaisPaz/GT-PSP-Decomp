/* GT PSP EBOOT 0x002f4840 - forward arg and self+0x10 to 0x43c89c. */
#include "r6_scene.h"

void r6_scene_tail_0043c89c(R6SceneObj10 *self, void *arg)
{
    r6_scene_fn_0043c89c(arg, &self->field_10);
}
