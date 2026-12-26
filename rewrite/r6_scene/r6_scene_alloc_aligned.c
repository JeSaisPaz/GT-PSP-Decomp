/* GT PSP EBOOT 0x00311490 - allocate a 64-byte aligned block of rounded size. */
#include "r6_scene.h"

void *r6_scene_alloc_aligned(u32 size, u32 aligned)
{
    void *(*fn)(u32, u32);

    if (aligned == 0)
        fn = (void *(*)(u32, u32))(const void *)r6_scene_fn_00331840;
    else
        fn = (void *(*)(u32, u32))(const void *)r6_scene_fn_003274d8;
    return fn(0x40, (size + 0x3fu) & ~0x3fu);
}
