/* GT PSP EBOOT 0x0030e22c - map each source byte through the 0x48ebc0 table into dst. */
#include "r6_scene.h"

void r6_scene_remap_bytes(u8 *dst, const u8 *src, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
        dst[i] = r6_scene_table_0048ebc0[src[i]];
}
