/* GT PSP EBOOT 0x00320d20 - set ring span fields and clear cursors. */
#include "r6_scene.h"

void r6_scene_ring_init(R6SceneRingBuf *self, u8 *a, u32 b, u32 c)
{
    GT_STORE_P(self->field_10 , a);
    self->field_14 = b;
    self->field_18 = c;
    self->field_0c = 0;
    self->field_04 = 0;
    self->field_08 = 0;
}
