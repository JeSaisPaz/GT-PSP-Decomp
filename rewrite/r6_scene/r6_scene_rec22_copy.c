/* GT PSP EBOOT 0x0033b7cc - copy the 0x16-byte record. */
#include "r6_scene.h"

void r6_scene_rec22_copy(R6SceneRec22 *dst, const R6SceneRec22 *src)
{
    dst->field_10 = src->field_10;
    dst->field_00 = src->field_00;
    dst->field_02 = src->field_02;
    dst->field_04 = src->field_04;
    dst->field_06 = src->field_06;
    dst->field_08 = src->field_08;
    dst->field_0a = src->field_0a;
    dst->field_0c = src->field_0c;
    dst->field_0e = src->field_0e;
    dst->field_14 = src->field_14;
    dst->field_15 = src->field_15;
}
