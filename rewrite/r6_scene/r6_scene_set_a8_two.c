/* GT PSP EBOOT 0x0030c93c - store two at +0xa8 of the object. */
#include "r6_scene.h"

u32 r6_scene_set_a8_two(u32 unused, R6SceneObjA8 *obj)
{
    (void)unused;
    obj->field_a8 = 2;
    return 0;
}
