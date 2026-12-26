/* GT PSP EBOOT 0x00317e50 - return word +0x78 of the second argument. */
#include "r6_scene.h"

u32 r6_scene_get_78_from_second(void *unused, R6SceneGetterObj *obj)
{
    (void)unused;
    return obj->field_78;
}
