/* GT PSP EBOOT 0x00324068 - clamp a value to the +0x60 limit, treating invalid limits as 0xffff. */
#include "r6_scene.h"

u32 r6_scene_clamp_limit_60(R6SceneTwoWords60 *self, u32 value)
{
    u32 limit = self->field_60;

    if (0xfffdu < limit - 1u)
        limit = 0xffffu;
    if (limit <= value)
        value = limit;
    return value;
}
