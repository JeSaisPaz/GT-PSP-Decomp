/* GT PSP EBOOT 0x002f2e90 - read the count pointed at +0x30, or 1. */
#include "r6_scene.h"

u32 r6_scene_size_count(const R6SceneSizeObj *self)
{
    if (GT_LOAD_P(u16, self->field_30) == 0)
        return 1;
    return (u32)*GT_LOAD_P(u16, self->field_30);
}
