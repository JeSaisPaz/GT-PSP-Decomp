/* GT PSP EBOOT 0x002faa88 - forward self and self+0x5c to 0x2fa3f8. */
#include "r6_scene.h"

void r6_scene_tail_002fa3f8(R6SceneSelf5c *self)
{
    r6_scene_fn_002fa3f8(self, &self->field_5c, self);
}
