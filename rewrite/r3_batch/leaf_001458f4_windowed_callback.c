/* GT PSP EBOOT 0x001458F4 - temporarily set the window halfword, run the two callbacks, restore it. */
#include "r3_batch.h"

void leaf_001458f4_windowed_callback(R3WindowState *self, u32 second, u32 half, void *fourth, void *fifth)
{
    u16 buffer[0x18];
    u16 saved = self->half_150;

    self->half_150 = (u16)half;
    r3_fn_001454d4(self, second, buffer, 0u);
    r3_fn_00145730((u32)self->byte_155, buffer, fourth, fifth);
    self->half_150 = saved;
}
