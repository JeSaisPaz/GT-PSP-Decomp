/* GT PSP EBOOT 0x002f40a8 - copy source words +0x0c/+0x10 to dest +4/+8. */
#include "r6_scene.h"

void r6_scene_copy_pair_fields(R6SceneCopyDst *dst, const R6SceneCopySrc *src)
{
    dst->field_04 = src->field_0c;
    dst->field_08 = src->field_10;
}
