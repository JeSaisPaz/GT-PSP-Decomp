/* GT PSP EBOOT 0x0031d590 - return signed 16-bit table entry or zero out of range. */
#include "r6_scene.h"

s32 r6_scene_int16_table_get(R6SceneInt16Table *self, s32 index)
{
    if (index < 0 || (s32)self->count <= index)
        return 0;
    return self->entry[index];
}
