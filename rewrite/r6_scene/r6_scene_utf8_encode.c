/* GT PSP EBOOT 0x00316c90 - encode one code point into UTF-8 bytes. */
#include "r6_scene.h"

u8 *r6_scene_utf8_encode(u8 *out, u32 code, u32 advance)
{
    s32 len = (3 - (u32)(code < 0x800u)) - (u32)(code < 0x80u);
    u8 tail = (u8)((code & 0x3fu) | 0x80u);

    if (len == 2) {
        out[0] = (u8)(((code & 0x7ffu) >> 6) | 0xc0u);
        out[1] = tail;
    } else if (len == 3) {
        out[0] = (u8)(((code & 0xffffu) >> 12) | 0xe0u);
        out[1] = (u8)(((code & 0xfffu) >> 6) | 0x80u);
        out[2] = tail;
    } else if (len == 1) {
        out[0] = (u8)code;
    }
    if ((u8)advance == 0)
        return out;
    return out + len;
}
