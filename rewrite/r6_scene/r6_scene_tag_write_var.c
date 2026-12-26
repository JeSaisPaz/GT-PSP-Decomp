/* GT PSP EBOOT 0x00324704 - write the 0x1F8B tag record carrying a value word. */
#include "r6_scene.h"

void r6_scene_tag_write_var(R6SceneTagKind *self, R6SceneTag10 *out, u32 value)
{
    u32 code = 4;

    if (self->field_04 != 0) {
        code = 3;
        if (self->field_04 == 9)
            code = 2;
    }
    out->bytes[0] = 0x1f;
    out->bytes[1] = 0x8b;
    out->bytes[2] = 8;
    out->bytes[3] = 0;
    out->bytes[4] = (u8)value;
    out->bytes[5] = (u8)(value >> 8);
    out->bytes[6] = (u8)(value >> 16);
    out->bytes[7] = (u8)(value >> 24);
    out->bytes[8] = (u8)code;
    out->bytes[9] = 0xff;
}
