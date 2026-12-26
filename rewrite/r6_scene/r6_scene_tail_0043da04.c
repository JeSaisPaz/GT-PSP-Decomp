/* GT PSP EBOOT 0x002f5784 - forward arg and self+0x2c to 0x43da04. */
#include "r6_scene.h"

void r6_scene_tail_0043da04(R6SceneTailObj2c *self, void *arg)
{
    r6_scene_fn_0043da04(arg, &self->field_2c);
}
