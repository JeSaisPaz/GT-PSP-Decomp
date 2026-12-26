/* GT PSP EBOOT 0x0030e268 - decode a base-128 varint through the 0x48ebc0 table and advance the input pointer. */
#include "r6_scene.h"

u32 r6_scene_decode_varint(GT_PTR32(const u8) *input)
{
    const u8 *p = GT_LOAD_P(const u8, *input);
    u8 mapped = r6_scene_table_0048ebc0[p[0]];
    u32 value = mapped & 0x7fu;

    while ((mapped & 0x80u) != 0) {
        p++;
        mapped = r6_scene_table_0048ebc0[p[0]];
        value = (value + 1u) * 0x80u + (mapped & 0x7fu);
    }
    GT_STORE_P(*input, p + 1);
    return value;
}
