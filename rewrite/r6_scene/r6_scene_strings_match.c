/* GT PSP EBOOT 0x00305718 - compare two strings through 0x331fd8. */
#include "r6_scene.h"

extern int r6_scene_fn_strcmp_00331fd8(const void *a, const void *b);

u32 r6_scene_strings_match(const void *a, const void *b);

u32 r6_scene_strings_match(const void *a, const void *b)
{
    return r6_scene_fn_strcmp_00331fd8(a, b) == 0;
}
