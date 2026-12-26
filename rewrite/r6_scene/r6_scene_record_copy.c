/* GT PSP EBOOT 0x0033a744 - copy a field record, clearing bytes +8/+9. */
#include "r6_scene.h"

void r6_scene_record_copy(R6SceneFieldRecord *dst, const R6SceneFieldRecord *src)
{
    dst->field_14 = src->field_14;
    dst->field_00 = src->field_00;
    dst->field_04 = src->field_04;
    dst->field_0c = src->field_0c;
    dst->field_10 = src->field_10;
    dst->field_08 = 0;
    dst->field_09 = 0;
}
