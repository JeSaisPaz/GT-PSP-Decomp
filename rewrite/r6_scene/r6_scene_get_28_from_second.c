/* GT PSP EBOOT 0x00317e30 - return word +0x28 of the second argument. */
#include "r6_scene.h"

u32 r6_scene_get_28_from_second(void *unused, R6SceneGetterObj *obj)
{
    (void)unused;
    return obj->field_28;
}
