/* GT PSP EBOOT 0x003246bc - write the 0xC5EEF7FF tag and negated flags word. */
#include "r6_scene.h"

void r6_scene_tag_write_negated(R6SceneTagSource *self, R6SceneTag8 *out)
{
    u32 neg = 0u - self->field_6c;

    out->bytes[0] = 0xc5;
    out->bytes[1] = 0xee;
    out->bytes[2] = 0xf7;
    out->bytes[3] = 0xff;
    out->bytes[4] = (u8)neg;
    out->bytes[5] = (u8)(neg >> 8);
    out->bytes[6] = (u8)(neg >> 16);
    out->bytes[7] = (u8)(neg >> 24);
}
