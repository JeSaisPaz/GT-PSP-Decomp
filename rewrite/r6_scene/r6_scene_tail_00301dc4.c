/* GT PSP EBOOT 0x002ff9f8 - forward the first word plus 200 to 0x301dc4. */
#include "r6_scene.h"

void r6_scene_tail_00301dc4(R6SceneBoxC8 *box, u32 value2, u32 value3)
{
    (void)r6_scene_fn_00301dc4(&GT_LOAD_P(R6SceneObjC8, box->ptr)->field_c8, value2, value3);
}
