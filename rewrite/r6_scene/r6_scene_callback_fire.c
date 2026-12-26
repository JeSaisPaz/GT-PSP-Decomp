/* GT PSP EBOOT 0x00309eb0 - clear and invoke the two callbacks at +0x48 and +0x30. */
#include "r6_scene.h"

void r6_scene_callback_fire(R6SceneCallbackObj *self)
{
    void (*first)(u32, void *) = GT_LOAD_FN(GtFn_R6SceneCallbackObj_cb48, self->cb48);
    void (*second)(u32, void *);

    GT_STORE_P(self->cb48 , 0);
    if (first != 0)
        first(self->field_4c, self);
    second = GT_LOAD_FN(GtFn_R6SceneCallbackObj_cb30, self->cb30);
    GT_STORE_P(self->cb30 , 0);
    if (second != 0)
        second(self->field_34, self);
}
