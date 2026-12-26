/* GT PSP EBOOT 0x002f8e94 - link-copy a source record when present. */
#include "r6_scene.h"

void r6_scene_link_copy(R6SceneLinkDst *dst, const R6SceneLinkSrc *src)
{
    GT_STORE_P(dst->field_00 , src);
    if (src == 0)
        return;
    dst->field_04 = src->field_04;
    dst->field_08 = src->field_08;
    dst->field_0c = src->field_10;
    dst->field_10 = src->field_14;
    dst->field_14 = src->field_18;
    dst->field_18 = src->field_1c;
}
