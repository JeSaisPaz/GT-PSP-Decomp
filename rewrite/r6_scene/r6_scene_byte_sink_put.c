/* GT PSP EBOOT 0x00323474 - append one byte through the cursor. */
#include "r6_scene.h"

void r6_scene_byte_sink_put(R6SceneByteSink *self, u8 value)
{
    u8 *cursor = GT_LOAD_P(u8, self->cursor);

    *cursor = value;
    GT_STORE_P(self->cursor , cursor + 1);
}
