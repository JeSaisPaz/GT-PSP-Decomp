/* GT PSP EBOOT 0x002f6bf4 - fill task output from source, converting two words to float. */
#include "r6_scene.h"

void r6_scene_init_task(R6SceneTaskSrc *src, R6SceneTaskOut *out)
{
    GT_STORE_P(out->field_00 , (u8 *)src + 0x2c);
    out->field_04 = 0;
    out->field_08 = 0;
    out->field_0c = (float)src->field_04;
    out->field_10 = (float)src->field_08;
}
