/* GT PSP EBOOT 0x002e5f78 - forward the two words to 0x331fd8. */
#include "r6_scene.h"

s32 r6_scene_tail_00331fd8(const u32 *a, const u32 *b)
{
    return r6_scene_fn_00331fd8(*a, *b);
}
