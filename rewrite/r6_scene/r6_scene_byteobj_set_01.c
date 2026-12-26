/* GT PSP EBOOT 0x0033b7a8 - set byte +1 to two and return it. */
#include "r6_scene.h"

u32 r6_scene_byteobj_set_01(R6SceneByteObj *self)
{
    self->field_01 = 2;
    return 2;
}
