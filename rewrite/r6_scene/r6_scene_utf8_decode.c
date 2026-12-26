/* GT PSP EBOOT 0x00316e1c - decode one UTF-8 character and optionally advance the cursor. */
#include "r6_scene.h"

u32 r6_scene_utf8_decode(GT_PTR32(const u8) *cursor, u32 advance)
{
    const u8 *src = GT_LOAD_P(const u8, *cursor);
    u32 lead = src[0];
    s32 len = r6_scene_utf8_len_0048f16c[lead];
    u32 value;

    if (len == 2) {
        value = ((lead & 0x1fu) << 6) | (src[1] & 0x3fu);
    } else {
        value = lead & 0x7fu;
        if (len != 1)
            value = 0;
        if (len == 3)
            value = ((lead & 0x0fu) << 12) | ((src[1] & 0x3fu) << 6) | (src[2] & 0x3fu);
    }
    if ((u8)advance != 0)
        GT_STORE_P(*cursor, src + len);
    return value;
}
