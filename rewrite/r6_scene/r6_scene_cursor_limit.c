/* GT PSP EBOOT 0x00323874 - clamp the cursor count and advance the cursor base. */
#include "r6_scene.h"

void r6_scene_cursor_limit(R6SceneCursor *self, u32 count)
{
    u32 limit = self->field_7c;
    u32 base = self->field_74;
    u32 value = (count != 0u && count < limit) ? count : limit;

    self->field_84 = self->field_90;
    self->field_78 = base + value;
    self->field_80 = base;
}
