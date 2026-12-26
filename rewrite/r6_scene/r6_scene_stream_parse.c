/* GT PSP EBOOT 0x002e1c60 - read tag, length and payload bytes from the +0x34 callback and update fields. */
#include "r6_scene.h"

void r6_scene_stream_parse(R6SceneStreamObj *self)
{
    u8 buffer[256] = {0}; /* reads before/without full fill where original reads unwritten stack bytes; 0 is the allowed deterministic choice. */
    u32 tag = GT_LOAD_FN(GtFn_R6SceneStreamObj_fn, self->fn)(self);
    u32 length = 0;
    u32 i;

    for (;;) {
        u32 value = GT_LOAD_FN(GtFn_R6SceneStreamObj_fn, self->fn)(self);
        length = (length << 7) | (value & 0x7fu);
        if ((value & 0x80u) == 0)
            break;
    }
    if (length > 0x100u)
        length = 0x100u;
    for (i = 0; i < length; i++)
        buffer[i] = GT_LOAD_FN(GtFn_R6SceneStreamObj_fn, self->fn)(self);
    if (tag == 0x2fu) {
        self->field_55 = 1;
    } else if (tag == 0x51u) {
        u32 packed = ((u32)buffer[0] << 16) | ((u32)buffer[1] << 8) | (u32)buffer[2];
        self->field_50 = (float)packed / (float)self->field_3e;
    }
}
