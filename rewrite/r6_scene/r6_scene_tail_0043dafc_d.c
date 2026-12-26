/* GT PSP EBOOT 0x002f58e0 - forward arg and self+0x40 to 0x43dafc. */
#include "r6_scene.h"

void r6_scene_tail_0043dafc_d(R6SceneTailObj40 *self, void *arg)
{
    r6_scene_fn_p_0043dafc(arg, &self->field_40);
}
