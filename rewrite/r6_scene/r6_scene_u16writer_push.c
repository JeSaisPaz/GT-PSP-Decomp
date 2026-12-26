/* GT PSP EBOOT 0x003233a0 - push a halfword into the writer if space remains. */
#include "r6_scene.h"

u32 r6_scene_u16writer_push(R6SceneU16Writer *self, u16 value)
{
    u16 *cursor = GT_LOAD_P(u16, self->cursor);
    u32 ok = cursor < GT_LOAD_P(u16, self->end);

    if (ok) {
        *cursor = value;
        GT_STORE_P(self->cursor , cursor + 1);
    }
    return ok;
}
