/* GT PSP EBOOT 0x002d12ac - copy the format 0 or 1 global header and return 1, else 0. */
#include "r6_scene.h"

u32 r6_scene_copy_header(const u32 *format_source, u32 *out)
{
    u32 i;

    if ((u32)format_source[1] == 0) {
        for (i = 0; i < 5; i++)
            out[i] = r6_scene_header0_0053c56c[i];
        return 1;
    }
    if ((u32)format_source[1] == 1) {
        for (i = 0; i < 34; i++)
            out[i] = r6_scene_header1_0053c4e4[i];
        return 1;
    }
    return 0;
}
