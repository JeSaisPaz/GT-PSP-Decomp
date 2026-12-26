/* GT PSP EBOOT 0x00313ae4 - install the callback at +0x48 with value at +0x50. */
#include "r6_scene.h"

void r6_scene_callback_init(R6SceneCallbackObj *self, u32 value)
{
    self->field_50 = value;
    GT_STORE_P(self->cb48 , (void (*)(u32, void *))(const void *)r6_scene_lab_00313ac8);
    self->field_4c = 0;
}
