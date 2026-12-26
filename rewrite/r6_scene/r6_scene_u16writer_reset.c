/* GT PSP EBOOT 0x00323384 - reset the halfword writer to its base. */
#include "r6_scene.h"

void r6_scene_u16writer_reset(R6SceneU16Writer *self)
{
    GT_STORE_P(self->end , GT_LOAD_P(u16, self->base) + self->count);
    GT_STORE_P(self->cursor , GT_LOAD_P(u16, self->base));
}
