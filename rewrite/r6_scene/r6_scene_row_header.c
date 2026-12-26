/* GT PSP EBOOT 0x00323e00 - build the two-byte row header from the row kind. */
#include "r6_scene.h"

void r6_scene_row_header(R6SceneRowKind *self, R6SceneRowHeader *out)
{
    u32 code = 0;
    u32 remainder;
    s32 kind = self->field_04;

    if (kind != 0) {
        if (kind < 6)
            code = 0x40;
        else if (kind < 9)
            code = 0x80;
        else
            code = 0xc0;
    }
    remainder = (code + 0x7800u) % 0x1fu;
    if (remainder != 0)
        code = (code | (0x1fu - remainder)) & 0xffu;
    out->field_01 = (u8)code;
    out->field_00 = 0x78;
}
