/* GT PSP EBOOT 0x002f36f8 - forward arg, self+8 and the +4 halfword to 0x43c6a4. */
#include "r6_scene.h"

void r6_scene_tail_0043c6a4(R6SceneTailObj08 *self, void *arg)
{
    r6_scene_fn_0043c6a4(arg, &self->field_08, (u32)self->field_04);
}
