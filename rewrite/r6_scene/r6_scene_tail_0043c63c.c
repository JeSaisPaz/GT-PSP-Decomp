/* GT PSP EBOOT 0x002f36e8 - forward arg and self+4 to 0x43c63c. */
#include "r6_scene.h"

void r6_scene_tail_0043c63c(R6SceneTailObj04 *self, void *arg)
{
    r6_scene_fn_0043c63c(arg, &self->field_04);
}
