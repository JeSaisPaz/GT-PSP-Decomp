/* GT PSP EBOOT 0x0032a314 - map a mode and offset into the fixed range for that mode. */
#include "r6_scene.h"

s32 r6_scene_range_class(u32 mode, s32 value)
{
    s32 raw;

    switch (mode) {
    case 0:
        return 0x10;
    case 2:
        raw = (s32)((u32)value + 0x60u);
        if (raw < 0x50)
            raw = 0x50;
        if (raw > 0x6f)
            raw = 0x6f;
        return raw;
    case 5:
        raw = (s32)((u32)value + 0x28u);
        if (raw < 0x20)
            raw = 0x20;
        if (raw > 0x2f)
            raw = 0x2f;
        return raw;
    case 6:
        value = (s32)((u32)value + 1u);
        /* fall through */
    case 3:
        raw = (s32)((u32)value + 0x18u);
        if (raw < 0x11)
            raw = 0x11;
        if (raw > 0x1f)
            raw = 0x1f;
        return raw;
    default:
        raw = (s32)((u32)value + 0x40u);
        if (raw < 0x30)
            raw = 0x30;
        if (raw > 0x4f)
            raw = 0x4f;
        return raw;
    }
}
