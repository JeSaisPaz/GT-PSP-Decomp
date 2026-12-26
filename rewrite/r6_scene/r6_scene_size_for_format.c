/* GT PSP EBOOT 0x002d5c18 - convert a byte size to the count of format units. */
#include "r6_scene.h"

s32 r6_scene_size_for_format(u32 format, s32 width, s32 unused_a2, s32 third,
                             s32 unused_t0, s32 size)
{
    (void)unused_a2;
    (void)unused_t0;
    if (size < 0)
        return size;
    if (format < 0x12u) {
        switch (format) {
        case 3:
            return (size / (width << 4)) * 28;
        case 5:
            return (size / (width << 2)) * 6;
        case 6:
            return (size / third) * 0x600;
        case 16:
        case 17:
            return size / (width << 2);
        default:
            break;
        }
    }
    return size / (width << 1);
}
