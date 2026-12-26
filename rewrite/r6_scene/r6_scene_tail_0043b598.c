/* GT PSP EBOOT 0x002ee640 - forward self+4 and its two words to 0x43b598. */
#include "r6_scene.h"

void r6_scene_tail_0043b598(R6SceneTwoWords *self)
{
    (void)r6_scene_fn_0043b598(&self->field_04, self->field_04, self->field_08);
}
